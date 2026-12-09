#!/usr/bin/env python3
"""Check our build of src/ against the release as a whole program (docs/DECOMPILATION.md, phase C).

usage: match_program.py <release.exe> <reference.exe> <candidate.exe> <pairs.txt> <report.txt> [<candidate.map>]

match_il.py proves each method body; this tool checks everything around them, row by row and byte by byte:

* the definition tables (TypeDef, MethodDef, Field): is the reference's row k paired with our row k? The
  pairing is match_il.py's (from pairs.txt, grown through code); definitions no code reaches (unused
  globals, the STL's types) are paired by position among the leftovers of the same kind;
* every other metadata table, compared with the RELEASE's rows by position, in canonical form (the
  program's own definitions by pairing, framework references by name, signatures parsed). The release's
  TypeDef/MethodDef/Field row numbers are the reference's (tools/jfref keeps them); its other tables are
  as the compiler and linker wrote them, plus the rows Spices.Net added, which are found by reachability
  (rows nothing kept refers to) and left out;
* the IL bodies' raw bytes including token numbers (so, with all tables in order, a body is the release's
  byte for byte), apart from string literals (the release calls a decryptor where we have ldstr), the
  obfuscator's ResourceManager subclass where we construct ResourceManager, and the 14 bodies the
  obfuscator moved (compared with their moved copies);
* the native layout: method body RVAs, FieldRVAs, the vtfixup table, the base relocations, and every image
  byte of each section outside the explained ranges (metadata, IL bodies, resources, strong-name
  signature, debug data). The end of .rdata after the metadata (CodeView record, vtfixup directory, RTTI,
  EH tables, import tables) is compared where it moved to: the obfuscator rewrote the metadata in place,
  larger, and the release's PDB path is longer (or ours is larger: longer names). Addresses and RVAs of it
  elsewhere move with it, and addresses in .bss, whose layout is reported once, are counted with that.
  Sections that moved whole (the same name and initialized size: .data, .rsrc and .reloc, pushed up by
  whole pages when our .rdata is larger) are compared where they are, and the addresses and RVAs of them
  (in code, data, FieldRVAs, vtfixups, relocations) move with them;
* the headers: the PE header and the linker's rich header (the objects linked, by tool);
* the assembly: name, version (AssemblyVersion("1.0.*") stamps the time of the build), flags, public key,
  assembly references (their hashes are of the build machine's framework files), assembly-level
  attributes, the manifest resources (names and content, against the reference, whose names jfref
  restored). A form's resources that differ only in its components' names, renamed with their fields
  (tools/renames.tsv), are listed as the readable names' and not counted: the renames the designer code's
  strings show (a component's Name, its resources' names) must carry the same entries, and the rest (menu
  items and the like, whose design-time entries alone carry their names) the same entries up to the name.

The first divergence of each table is reported, with the reference's name (de4dot's) and ours. The
optional .map (link /MAP) names our side of a differing native address and gives .bss's start.
MATCH_PROGRAM_DUMP=<dir> writes both sides' rows, the pairings, the differing bodies and each section's
unexplained bytes there. Exit code 1 if anything differs that isn't explained by the obfuscator, the
signing key, build paths and times, or the build machine's framework files and libusb0.lib.
"""
import bisect
import collections
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cil  # noqa: E402
from match_il import Matcher, pair  # noqa: E402
from verify_reference import DEFS, Image, Verifier  # noqa: E402

TOKEN_TABLES = {0x01: 'TypeRef', 0x02: 'TypeDef', 0x04: 'Field', 0x06: 'MethodDef', 0x0A: 'MemberRef',
                0x11: 'StandAloneSig', 0x1B: 'TypeSpec', 0x1A: 'ModuleRef', 0x23: 'AssemblyRef'}
# Tables compared by position with the release (the definition tables are compared through the pairing).
ROW_TABLES = ('TypeRef', 'MemberRef', 'StandAloneSig', 'TypeSpec', 'ModuleRef', 'AssemblyRef', 'CustomAttribute',
              'FieldMarshal', 'DeclSecurity', 'ClassLayout', 'FieldRva', 'NestedClass', 'Param')


class Program:
    def __init__(self, o, r, c, m):
        self.o, self.r, self.c, self.m = o, r, c, m
        self.issues = collections.OrderedDict()  # section -> [lines]
        self.known = []  # (section, line): the known differences, docs/DECOMPILATION.md phase C
        self.notes = collections.OrderedDict()
        self.v = Verifier(o, r)
        self.v.find_decryptors()
        self.v.find_resmgr()
        self.kept = {t: len(r.rows(t)) for t in DEFS}  # release rows 1..n are the compiled program's

    def issue(self, section, msg):
        self.issues.setdefault(section, []).append(msg)

    def known_or_issue(self, section, msg, known):
        """A known difference (phase C's open ones, docs/DECOMPILATION.md) is listed but not counted; past
        the documented extent it is an issue again."""
        if known:
            self.known.append((section, msg))
        else:
            self.issue(section, msg)

    # ---- positional pairing of what no code reaches
    def leftovers(self):
        """Pair the definitions match_il's pairing didn't reach (unused globals, unreferenced native types,
        methods nothing calls) with the candidate's leftovers of the same kind, in table order."""
        r, c, m = self.r, self.c, self.m
        n = collections.Counter()
        for t in ('TypeDef', 'Field', 'MethodDef'):
            for _ in range(3):  # pairing a type pairs nothing else, but fields and types key on each other
                ra = [a for a in range(1, len(r.rows(t)) + 1) if a not in m.pairs[t]]
                cb = [b for b in range(1, len(c.rows(t)) + 1) if b not in m.rev[t]]
                if t == 'Field':
                    # first by address: a global at the release's address whose content is a pointer (a __unep
                    # thunk pointer, say) differs only where the layout does
                    at = {}
                    for b in cb:
                        rva = c.fieldrva.get(b)
                        if rva is not None:
                            at.setdefault((rva, self.kind(c, 'c', t, b)[:3]), []).append(b)
                    for a in ra:
                        rva = r.fieldrva.get(a)
                        lst = at.get((rva, self.kind(r, 'r', t, a)[:3])) if rva is not None else None
                        if lst:
                            b = lst.pop(0)
                            m.pairs[t][a], m.rev[t][b] = b, a
                            n[t] += 1
                    ra = [a for a in ra if a not in m.pairs[t]]
                    cb = [b for b in cb if b not in m.rev[t]]
                byk = collections.defaultdict(list)
                for b in cb:
                    byk[self.kind(c, 'c', t, b)].append(b)
                for a in ra:
                    lst = byk.get(self.kind(r, 'r', t, a))
                    if lst:
                        b = lst.pop(0)
                        m.pairs[t][a], m.rev[t][b] = b, a
                        n[t] += 1
        return n

    def kind(self, img, side, t, rid):
        row = img.row(t, rid)
        if t == 'TypeDef':
            enc = img.enclosing.get(rid)
            if enc is not None:
                enc = self.mapdef(side, ('def', 'TypeDef', enc))
            return (row.struct.Flags, img.layout.get(rid), enc, self.mapdef(side, img.coded(row.Extends)),
                    len(img.type_fields[rid]), len(img.type_methods[rid]))
        owner = self.mapdef(side, ('def', 'TypeDef', (img.field_owner if t == 'Field' else img.method_owner)[rid]))
        sig = self.mapdef(side, img.sig(row.Signature.value, 'member'))
        if t == 'Field':
            rva = img.fieldrva.get(rid)
            data = None
            if rva is not None:
                size = Matcher.field_size(img, img.sig(row.Signature.value, 'member'))
                data = Matcher.read(img, rva, size or 0)
            return (row.struct.Flags, owner, sig, data)
        return (row.struct.Flags, row.struct.ImplFlags, owner, sig, bool(row.Rva))

    # ---- canonical forms, with our definitions written as the reference's
    def mapdef(self, side, x):
        if isinstance(x, tuple):
            if len(x) == 3 and x[0] == 'def':
                if side == 'c':
                    p = self.m.rev[x[1]].get(x[2])
                    return ('def', x[1], p) if p is not None else ('ours', x[1], x[2])
                return x
            return tuple(self.mapdef(side, e) for e in x)
        return x

    def raw_coded(self, img, ci):
        """A coded index as written (a MemberRef stays a MemberRef: img.coded resolves those on TypeDefs)."""
        if ci is None or ci.table is None or not ci.row_index:
            return None
        n, rid = ci.table.name, ci.row_index
        if n in DEFS:
            return ('def', n, rid)
        return (n, rid)

    def row_canon(self, img, side, t, rid):
        row = img.row(t, rid)
        mp = lambda x: self.mapdef(side, x)  # noqa: E731
        if t == 'TypeRef':
            return img.typeref(rid)
        if t == 'MemberRef':
            par = self.raw_coded(img, row.Class)
            if par[0] == 'TypeRef':
                par = img.typeref(par[1])
            elif par[0] == 'TypeSpec':
                par = ('typespec', img.sig(img.row('TypeSpec', par[1]).Signature.value, 'type'))
            elif par[0] == 'ModuleRef':
                par = ('modref', str(img.row('ModuleRef', par[1]).Name))
            return ('memberref', mp(par), str(row.Name), mp(img.sig(row.Signature.value, 'member')))
        if t == 'StandAloneSig':
            return mp(img.sig(row.Signature.value, 'member'))
        if t == 'TypeSpec':
            return mp(img.sig(row.Signature.value, 'type'))
        if t == 'ModuleRef':
            return str(row.Name)
        if t == 'AssemblyRef':
            return (str(row.Name), row.MajorVersion, row.MinorVersion, row.BuildNumber, row.RevisionNumber,
                    row.struct.Flags, bytes(row.PublicKey.value) if row.PublicKey else b'', str(row.Culture or ''))
        if t == 'CustomAttribute':
            par = self.raw_coded(img, row.Parent)
            if par and par[0] in ('Assembly', 'Module'):
                par = (par[0],)
            return (mp(par), mp(img.coded(row.Type)), bytes(row.Value.value) if row.Value else b'')
        if t == 'FieldMarshal':
            return (mp(self.param_or_field(img, row.Parent)), bytes(row.NativeType.value))
        if t == 'DeclSecurity':
            return (row.Action, mp(self.raw_coded(img, row.Parent)), bytes(row.PermissionSet.value))
        if t == 'ClassLayout':
            return (row.PackingSize, row.ClassSize, mp(('def', 'TypeDef', row.Parent.row_index)))
        if t == 'FieldRva':
            return (row.Rva, mp(('def', 'Field', row.Field.row_index)))
        if t == 'NestedClass':
            return (mp(('def', 'TypeDef', row.NestedClass.row_index)), mp(('def', 'TypeDef', row.EnclosingClass.row_index)))
        if t == 'Param':
            return (mp(self.param_owner(img)[rid]), row.Sequence, row.struct.Flags)
        raise ValueError(t)

    def param_owner(self, img):
        key = ('param_owner', id(img))
        if key not in self.__dict__:
            d = {}
            for mrid, ps in img.params.items():
                for seq, prid in ps.items():
                    d[prid] = ('def', 'MethodDef', mrid)
            self.__dict__[key] = d
        return self.__dict__[key]

    def param_or_field(self, img, ci):
        if ci.table.name == 'Field':
            return ('def', 'Field', ci.row_index)
        p = img.row('Param', ci.row_index)
        return ('param', self.param_owner(img).get(ci.row_index), p.Sequence)

    # ---- the release's own rows: what the kept program refers to
    def release_reach(self):
        """The release's own rows of each table: all of them except the obfuscator's, i.e. the rows that only
        its definitions (types, methods and fields after the reference's last row, and its three marker
        attributes) refer to. The compiler also writes rows nothing refers to (unused TypeRefs, field
        signatures in StandAloneSig), so rows are judged by who refers to them, not by whether they're used."""
        o = self.o
        kt, km, kf = self.kept['TypeDef'], self.kept['MethodDef'], self.kept['Field']
        kept = self.walk(range(1, kt + 1), range(1, km + 1), range(1, kf + 1), obfuscator=False)
        obf = self.walk(range(kt + 1, len(o.rows('TypeDef')) + 1), range(km + 1, len(o.rows('MethodDef')) + 1),
                        range(kf + 1, len(o.rows('Field')) + 1), obfuscator=True)
        own = {}
        for t in ROW_TABLES:
            rows = set(range(1, len(o.rows(t)) + 1))
            if t in ('TypeRef', 'MemberRef', 'StandAloneSig', 'TypeSpec', 'ModuleRef', 'AssemblyRef'):
                # These tables aren't sorted: the obfuscator appended its rows. Count them by who refers to
                # them, then take the rows before them: a compiler row the obfuscator stopped using (the
                # ResourceManager constructor, whose calls it redirected) is still the compiler's, and a row it
                # appended that the program's own bodies now reach (String.Intern) is still its own.
                n = len(rows - (obf[t] - kept[t]))
                own[t] = set(range(1, n + 1))
            else:
                own[t] = rows - obf[t]
        return own

    def walk(self, types, methods, fields, obfuscator):
        o, v = self.o, self.v
        reach = collections.defaultdict(set)
        todo = collections.deque()

        def tok(t, rid):
            if rid and rid not in reach[t]:
                reach[t].add(rid)
                todo.append((t, rid))

        def sig(blob, mode='member'):
            for t, rid in self.sig_tokens(bytes(blob), mode):
                tok(t, rid)

        def drain():
            while todo:
                t, rid = todo.popleft()
                if t == 'MemberRef':
                    row = o.row('MemberRef', rid)
                    tok(row.Class.table.name, row.Class.row_index)
                    sig(row.Signature.value)
                elif t == 'TypeRef':
                    sc = o.row('TypeRef', rid).ResolutionScope
                    if sc.table is not None and sc.row_index:
                        tok(sc.table.name, sc.row_index)
                elif t in ('StandAloneSig', 'TypeSpec'):
                    sig(o.row(t, rid).Signature.value, 'type' if t == 'TypeSpec' else 'member')

        types, methods, fields = set(types), set(methods), set(fields)
        for i in types:
            row = o.row('TypeDef', i)
            if row.Extends and row.Extends.table is not None and row.Extends.row_index:
                tok(row.Extends.table.name, row.Extends.row_index)
        for i in fields:
            sig(o.row('Field', i).Signature.value)
        for i in methods:
            row = o.row('MethodDef', i)
            sig(row.Signature.value)
            if row.Rva and not row.ImplFlags.miNative:
                body = o.body(i) if obfuscator else self.release_body(i)
                if body.locsig:
                    tok('StandAloneSig', body.locsig & 0xFFFFFF)
                for e in body.eh:
                    if e[0] == 0:
                        tok(TOKEN_TABLES[e[5] >> 24], e[5] & 0xFFFFFF)
                for off, name, kind, val, size in cil.decode(body.code):
                    if kind == 'tok' and (val >> 24) in TOKEN_TABLES:
                        t, rid = TOKEN_TABLES[val >> 24], val & 0xFFFFFF
                        if t == 'MethodDef' and rid in v.decryptors and not obfuscator:
                            continue
                        tok(t, rid)
        drain()
        owner = self.param_owner(o)
        for i, row in enumerate(o.rows('CustomAttribute'), 1):
            par = self.raw_coded(o, row.Parent)
            if par[0] in DEFS:
                mine = par[2] in (types if par[0] == 'TypeDef' else methods if par[0] == 'MethodDef' else fields)
            elif par[0] == 'Param':
                mine = owner.get(par[1], (0, 0, 0))[2] in methods
            else:
                mine = self.ca_is_obfuscators(o, row) == obfuscator
            if mine:
                reach['CustomAttribute'].add(i)
                tok(row.Type.table.name, row.Type.row_index)
        drain()
        for t, col, mine in (('ClassLayout', 'Parent', types), ('NestedClass', 'NestedClass', types),
                             ('FieldRva', 'Field', fields)):
            for i, row in enumerate(o.rows(t), 1):
                if getattr(row, col).row_index in mine:
                    reach[t].add(i)
        for i, row in enumerate(o.rows('Param'), 1):
            if owner.get(i, (0, 0, 0))[2] in methods:
                reach['Param'].add(i)
        for i, row in enumerate(o.rows('FieldMarshal'), 1):
            p = row.Parent
            if (p.table.name == 'Field' and p.row_index in fields) or (
                    p.table.name == 'Param' and owner.get(p.row_index, (0, 0, 0))[2] in methods):
                reach['FieldMarshal'].add(i)
        for i, row in enumerate(o.rows('DeclSecurity'), 1):
            p = self.raw_coded(o, row.Parent)
            if (p[0] == 'MethodDef' and p[2] in methods) or (p[0] == 'TypeDef' and p[2] in types) or (
                    p[0] not in DEFS and not obfuscator):
                reach['DeclSecurity'].add(i)
        return reach

    def kept_param(self, img, prid):
        owner = self.param_owner(img).get(prid)
        return owner is not None and owner[2] <= self.kept['MethodDef']

    def ca_is_obfuscators(self, o, row):
        ctor = o.coded(row.Type)  # the three markers' constructors are methods of the obfuscator's types
        return ctor is not None and ctor[0] == 'def' and ctor[2] > self.kept[ctor[1]]

    def sig_tokens(self, blob, mode='member'):
        """The (table, rid) of every TypeDefOrRef token in a signature blob."""
        out = []
        pos = [0]

        def u():
            b = blob[pos[0]]
            if b & 0x80 == 0:
                pos[0] += 1
                return b
            if b & 0xC0 == 0x80:
                v = ((b & 0x3F) << 8) | blob[pos[0] + 1]
                pos[0] += 2
                return v
            v = ((b & 0x1F) << 24) | (blob[pos[0] + 1] << 16) | (blob[pos[0] + 2] << 8) | blob[pos[0] + 3]
            pos[0] += 4
            return v

        def tdr():
            v = u()
            out.append((('TypeDef', 'TypeRef', 'TypeSpec', '?')[v & 3], v >> 2))

        def typ():
            e = blob[pos[0]]
            pos[0] += 1
            if e in (0x0F, 0x10, 0x1D, 0x45, 0x41):
                typ()
            elif e in (0x11, 0x12):
                tdr()
            elif e in (0x1F, 0x20):
                tdr()
                typ()
            elif e == 0x14:
                typ()
                u()
                for _ in range(u()):
                    u()
                for _ in range(u()):
                    u()
            elif e in (0x13, 0x1E):
                u()
            elif e == 0x1B:
                method()
            elif e == 0x15:
                typ()
                for _ in range(u()):
                    typ()

        def method():
            cc = blob[pos[0]]
            pos[0] += 1
            if cc & 0x10:
                u()
            n = u()
            typ()
            for _ in range(n):
                if blob[pos[0]] == 0x41:
                    pos[0] += 1
                typ()

        cc = blob[0]
        if mode == 'type':
            typ()
        elif cc & 0x0F == 0x06:
            pos[0] = 1
            typ()
        elif cc & 0x0F == 0x07:
            pos[0] = 1
            for _ in range(u()):
                typ()
        elif cc & 0x0F == 0x08:
            pos[0] = 1
            n = u()
            typ()
            for _ in range(n):
                typ()
        else:
            method()
        return out

    def release_body(self, rid):
        """The release's body of a kept method; for the 14 the obfuscator moved, the moved copy."""
        p = self.v.proxy_target(rid) if rid not in self.v.decryptors else None
        return self.o.body(p if p is not None else rid)

    # ---- comparisons
    def definitions(self, out):
        r, c, m = self.r, self.c, self.m
        out.append('Definition tables (reference row k against our row k; pairing by code, then by position '
                   'among the rest):')
        for t in ('TypeDef', 'MethodDef', 'Field'):
            n_r, n_c = len(r.rows(t)), len(c.rows(t))
            in_place = sum(1 for a in range(1, n_r + 1) if m.pairs[t].get(a) == a)
            unpaired_r = [a for a in range(1, n_r + 1) if a not in m.pairs[t]]
            unpaired_c = [b for b in range(1, n_c + 1) if b not in m.rev[t]]
            out.append('  %-9s reference %5d rows, ours %5d; paired %5d; in place %5d; unpaired: reference %d, ours %d'
                       % (t, n_r, n_c, len(m.pairs[t]), in_place, len(unpaired_r), len(unpaired_c)))
            first = None
            for k in range(1, max(n_r, n_c) + 1):
                if m.pairs[t].get(k) != k or k > n_r:
                    first = k
                    break
            if first is not None:
                a = first
                b = m.pairs[t].get(a)
                where = 'row %d: reference %s is our %s; our row %d is %s' % (
                    a, r.name(t, a) if a <= n_r else '(none)', c.name(t, b) if b else '(unpaired)',
                    a, ('%s (the reference\'s %s)' % (c.name(t, a), r.name(t, m.rev[t][a])) if a in m.rev[t]
                        else c.name(t, a) + ' (unpaired)') if a <= n_c else '(none)')
                self.issue('definitions', '%s first divergence at %s' % (t, where))
                out.append('    first divergence at ' + where)
            for a in unpaired_r[:20]:
                out.append('    only in the reference: %s %s' % (r.name(t, a), self.describe(r, t, a)))
            for b in unpaired_c[:20]:
                out.append('    only ours: %s %s' % (c.name(t, b), self.describe(c, t, b)))
            if len(unpaired_r) > 20 or len(unpaired_c) > 20:
                out.append('    ... %d and %d more' % (max(0, len(unpaired_r) - 20), max(0, len(unpaired_c) - 20)))
            if unpaired_r or unpaired_c:
                self.issue('definitions', '%s: %d reference rows and %d of ours unpaired' % (t, len(unpaired_r), len(unpaired_c)))
            dump = os.environ.get('MATCH_PROGRAM_DUMP')
            if dump:  # row k: the reference's row, our row paired with it, and our row k
                os.makedirs(dump, exist_ok=True)
                with open(os.path.join(dump, '%s.pairs.txt' % t), 'w', encoding='utf-8') as f:
                    for k in range(1, max(n_r, n_c) + 1):
                        b = m.pairs[t].get(k)
                        f.write('%5d %s %-40s = %-40s | ours %s\n' % (
                            k, '  ' if b == k else '!=', r.name(t, k) if k <= n_r else '-',
                            c.name(t, b) if b else '-', c.name(t, k) if k <= n_c else '-'))
        # owners: a type's member list is contiguous, so per-type order follows from the table order
        out.append('')

    def describe(self, img, t, rid):
        if t == 'TypeDef':
            return '(layout %s)' % (img.layout.get(rid),)
        if t == 'Field':
            rva = img.fieldrva.get(rid)
            return '(%s)' % ('RVA %#x' % rva if rva else 'no RVA')
        row = img.row(t, rid)
        return '(%s)' % ('native' if row.ImplFlags.miNative else 'IL' if row.Rva else 'no body')

    def rows(self, out, reach):
        o, c = self.o, self.c
        out.append('Other metadata tables (the release\'s rows, the obfuscator\'s left out, against ours by position):')
        for t in ROW_TABLES:
            ra = sorted(reach.get(t, ()))
            n_obf = len(o.rows(t)) - len(ra)
            xa = [self.row_canon(o, 'o', t, i) for i in ra]
            cb = list(range(1, len(c.rows(t)) + 1))
            xb = [self.row_canon(c, 'c', t, j) for j in cb]
            if t == 'Param':
                # The obfuscator removed every Param row that only carried a name: compare the ones it kept.
                keep = {x[:2] for x in xa}
                pairs = [(x, j) for x, j in zip(xb, cb) if x[:2] in keep]
                xb = [x for x, _ in pairs]
                cb = [j for _, j in pairs]
            dump = os.environ.get('MATCH_PROGRAM_DUMP')
            if dump:  # both sides' canonical rows, one per line, for a diff
                os.makedirs(dump, exist_ok=True)
                for side, xs in (('release', xa), ('ours', xb)):
                    with open(os.path.join(dump, '%s.%s.txt' % (t, side)), 'w', encoding='utf-8') as f:
                        f.write(''.join(self.show(x) + '\n' for x in xs))
            same = sum(1 for x, y in zip(xa, xb) if x == y)
            line = '  %-16s release %5d rows (%d the obfuscator\'s), ours %5d; equal by position %5d' % (
                t, len(ra), n_obf, len(xb), same)
            out.append(line)
            diff = next((k for k, (x, y) in enumerate(zip(xa, xb)) if x != y), None)
            if diff is None and len(xa) != len(xb):
                diff = min(len(xa), len(xb))
            if diff is not None:
                x = xa[diff] if diff < len(xa) else '(none)'
                y = xb[diff] if diff < len(xb) else '(none)'
                msg = 'first divergence at row %d (release row %s, ours %s): release %s; ours %s' % (
                    diff + 1, ra[diff] if diff < len(ra) else '-', cb[diff] if diff < len(cb) else '-',
                    self.show(x), self.show(y))
                out.append('    ' + msg)
                lo, hi = self.bss
                if t == 'FieldRva' and len(xa) == len(xb) and all(
                        x == y or (x[1] == y[1] and (y[0] == x[0] + self.move(x[0]) or
                                                     (self.bss_o[0] <= x[0] < self.bss_o[1] and lo <= y[0] < hi)))
                        for x, y in zip(xa, xb)):
                    out.append('    the rows that differ are globals\' addresses: %szero-filled globals\' (.bss), the '
                               '.bss layout, under Native layout' % (
                                   'moved with their section (%d), and ' % sum(
                                       1 for x, y in zip(xa, xb) if x != y and self.move(x[0]) and
                                       y[0] == x[0] + self.move(x[0])) if self.moves else ''))
                elif t == 'Param' and not self.param_explained(xa, xb):
                    self.issue('tables', 'Param: ' + msg)
                elif t == 'CustomAttribute' and self.ca_explained(xa, xb):
                    several, moved = self.ca_explained(xa, xb)
                    out.append('    explained: the same rows for each owner, the owners in the same order; only the order '
                               'within an owner differs (%d of the %d owners with several rows), which is the '
                               'obfuscator\'s: it sorted the table again (its own three assembly attributes are among '
                               'the assembly\'s)' % (moved, several))
                elif t != 'Param':
                    self.issue('tables', '%s: %s' % (t, msg))
        out.append('')

    @staticmethod
    def ca_explained(xa, xb):
        """CustomAttribute rows equal as runs of one owner each, the rows of a run compared as a multiset:
        (owners with several rows, those whose rows are in another order), or None."""
        def runs(xs):
            out = []
            for x in xs:
                if out and out[-1][0] == x[0]:
                    out[-1][1].append(repr(x))
                else:
                    out.append((x[0], [repr(x)]))
            return out
        a, b = runs(xa), runs(xb)
        if [(p, sorted(rs)) for p, rs in a] != [(p, sorted(rs)) for p, rs in b]:
            return None
        return (sum(1 for _, rs in a if len(rs) > 1), sum(1 for (_, r1), (_, r2) in zip(a, b) if r1 != r2))

    @staticmethod
    def param_explained(xa, xb):
        return False

    def show(self, x):
        r, c = self.r, self.c
        if isinstance(x, tuple):
            if len(x) == 3 and x[0] == 'def':
                return r.name(x[1], x[2]) if x[2] <= len(r.rows(x[1])) else 'release-only %s #%d' % (x[1], x[2])
            if len(x) == 3 and x[0] == 'ours':
                return 'ours:' + c.name(x[1], x[2])
            if x and x[0] == 'typeref':
                return '[%s]%s.%s' % (x[1][1] if x[1] and x[1][0] == 'asm' else self.show(x[1]), x[2], x[3])
            return '(' + ', '.join(self.show(e) for e in x) + ')'
        if isinstance(x, bytes):
            return x[:24].hex() + ('...' if len(x) > 24 else '')
        return repr(x)

    def bodies(self, out, reach):
        """Raw IL bytes, token numbers included, against the release; a release token is renumbered to its
        position among the release's compiled rows (the obfuscator's rows left out)."""
        o, c, m, v = self.o, self.c, self.m, self.v
        index = {}
        for t in ('TypeRef', 'MemberRef', 'StandAloneSig', 'TypeSpec'):
            index[t] = {rid: k for k, rid in enumerate(sorted(reach.get(t, ())), 1)}
        same = differ = 0
        first = None
        diffs = []
        resmgr = 0
        for a in range(1, self.kept['MethodDef'] + 1):
            row = o.row('MethodDef', a)
            if not row.Rva or row.ImplFlags.miNative:
                continue
            b = m.pairs['MethodDef'].get(a)
            if b is None:
                continue
            ba, bb = self.release_body(a), c.body(b)
            ra = bytearray(o.rd(ba.rva, ba.end - ba.rva))
            rb = bytearray(c.rd(bb.rva, bb.end - bb.rva))
            ia, ib = list(cil.decode(ba.code)), list(cil.decode(bb.code))
            ok = len(ra) == len(rb) and len(ia) == len(ib)
            if ok:
                hs = 12 if ba.fat else 1
                for x, y in zip(ia, ib):
                    if x[2] != 'tok':
                        continue
                    p = hs + x[0] + x[4] - 4
                    if (x[1] == 'call' and (x[3] >> 24) == 6 and (x[3] & 0xFFFFFF) in v.decryptors) or y[1] == 'ldstr':
                        ra[hs + x[0]:p + 4] = rb[hs + x[0]:p + 4] = bytes(p + 4 - hs - x[0])
                        continue
                    if (x[1] == 'newobj' and (x[3] >> 24) == 6 and (x[3] & 0xFFFFFF) in v.resmgr_ctors
                            and (y[3] >> 24) == 0x0A
                            and self.row_canon(c, 'c', 'MemberRef', y[3] & 0xFFFFFF) == v.resmgr_ctors[x[3] & 0xFFFFFF]):
                        # the obfuscator's ResourceManager subclass (it renamed the resources), where the
                        # compiler, and so ours, constructs the plain ResourceManager
                        ra[p:p + 4] = rb[p:p + 4]
                        resmgr += 1
                        continue
                    ra[p:p + 4] = self.retoken(x[3], index)
                for p in ba.tok_pos:
                    t = int.from_bytes(ra[p:p + 4], 'little')
                    ra[p:p + 4] = self.retoken(t, index)
                ok = ra == rb
            if ok:
                same += 1
            else:
                differ += 1
                if first is None:
                    first = (a, b)
                at = next((k for k, (x, y) in enumerate(zip(ra, rb)) if x != y), min(len(ra), len(rb)))
                diffs.append('%s (ours %s): %d and %d bytes, first different at %d: %s, ours %s' % (
                    self.r.name('MethodDef', a), c.name('MethodDef', b), len(ra), len(rb), at,
                    bytes(ra[at:at + 8]).hex(), bytes(rb[at:at + 8]).hex()))
        dump = os.environ.get('MATCH_PROGRAM_DUMP')
        if dump:  # the bodies that differ, with where
            with open(os.path.join(dump, 'bodies.txt'), 'w', encoding='utf-8') as f:
                f.write(''.join(d + '\n' for d in diffs))
        out.append('IL bodies against the release, raw bytes with token numbers (strings and the obfuscator\'s '
                   'rows aside): %d identical, %d different' % (same, differ))
        if resmgr:
            out.append('  explained: %d constructions of the obfuscator\'s ResourceManager subclass (it renamed the forms\' '
                       'resources), where ours, as the compiler wrote them, construct ResourceManager' % resmgr)
        if first:
            msg = 'first different body: %s (ours %s)' % (self.r.name('MethodDef', first[0]), c.name('MethodDef', first[1]))
            out.append('  ' + msg)
            self.issue('bodies', '%d bodies differ in raw bytes; %s' % (differ, msg))
        out.append('')

    def retoken(self, tok, index):
        t = TOKEN_TABLES.get(tok >> 24)
        if t in index:
            k = index[t].get(tok & 0xFFFFFF)
            if k is not None:
                tok = (tok & 0xFF000000) | k
        return tok.to_bytes(4, 'little')

    # ---- the native image: what moved for explained reasons, and the .bss layout
    def prepare(self, cmap):
        """Find .bss (the zero-filled end of .data) and the moved end of .rdata, which the native comparisons
        take into account."""
        o, c = self.o, self.c
        self.base = c.dn.OPTIONAL_HEADER.ImageBase
        data = next(s for s in c.dn.sections if s.Name.rstrip(b'\0') == b'.data')
        lo = data.VirtualAddress + data.SizeOfRawData
        for sec, off, size, name in (cmap.groups if cmap else ()):
            if name == '.bss':
                lo = c.dn.sections[sec - 1].VirtualAddress + off
        # Sections that moved whole: the same name and initialized size, at another address. A larger .rdata
        # (longer names in the metadata and the forms' resources) pushes .data, .rsrc and .reloc up by whole
        # pages; what refers to them moves by the same amount.
        self.moves = []  # (the release's start, end, how far ours is)
        for s in o.dn.sections:
            sc = next((x for x in c.dn.sections if x.Name == s.Name), None)
            if sc and sc.VirtualAddress != s.VirtualAddress and sc.SizeOfRawData == s.SizeOfRawData:
                self.moves.append((s.VirtualAddress, s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData),
                                   sc.VirtualAddress - s.VirtualAddress))
        # the release's initialized data is the same size as ours (compared byte by byte); its .bss can end
        # elsewhere
        self.bss = (lo, data.VirtualAddress + data.Misc_VirtualSize)
        data_o = next(s for s in o.dn.sections if s.Name.rstrip(b'\0') == b'.data')
        dd = data.VirtualAddress - data_o.VirtualAddress
        self.bss_o = (lo - dd, data_o.VirtualAddress + data_o.Misc_VirtualSize)
        self.moved_fields = 0  # globals at the release's address moved with their section
        self.relocs_same = False
        self.renamed = []  # the readable names' differences (tools/renames.tsv): listed, not counted
        self.bss_fields = []   # (release field, its RVA, ours)
        self.bss_pointers = 0  # pointers into .bss, in the code and data, that differ
        self.bss_sizes = None  # (the release's .bss size, ours) when they differ
        self.tail = self.rdata_tail()

    def rdata_tail(self):
        """The end of .rdata after the metadata: the CodeView record (the PDB's path), then the vtfixup
        directory, the CRT's RTTI and EH tables and the import tables. Spices.Net rewrote the metadata in
        place, larger, and laid out what follows it again behind it; the release's PDB path, the author's
        build path, is also longer than ours. So the end of .rdata is ours moved: by d1 up to a cut and by d2
        from it on, where one layout padded a section group to its alignment and the other didn't need to: the
        release's when d2 > d1, ours when d2 < d1 (a longer build path, such as the IDE's work\\vs\\Debug). The
        cut is found: the 4-aligned place before the import directory that best splits the bytes, with zeros in
        the padding."""
        o, c = self.o, self.c

        def codeview(img):
            cl = img.dn.net.struct
            end = cl.MetaDataRva + cl.MetaDataSize
            if bytes(img.rd(end, 4)) != b'RSDS':
                return None
            path = bytes(img.rd(end + 24, 1024)).split(b'\0')[0]
            return end, (end + 24 + len(path) + 1 + 3) & ~3, path.decode('latin1')
        a, b = codeview(o), codeview(c)
        if not a or not b:
            return None
        imp_o = o.dn.OPTIONAL_HEADER.DATA_DIRECTORY[1].VirtualAddress
        imp_c = c.dn.OPTIONAL_HEADER.DATA_DIRECTORY[1].VirtualAddress
        so, sc = o.sec(a[0]), c.sec(b[0])
        end_o, end_c = so.VirtualAddress + so.Misc_VirtualSize, sc.VirtualAddress + sc.Misc_VirtualSize
        d1, d2 = a[1] - b[1], imp_o - imp_c
        if not b[1] <= imp_c < end_c or end_o - end_c != d2 or not -16 < d2 - d1 < 16:
            return None
        gap_o, gap_c = max(d2 - d1, 0), max(d1 - d2, 0)  # the padding at the cut: the release's, or ours
        # the cut: bytes before it (and before our padding) compared at d1, from it on at d2 (prefix sums of
        # mismatches)
        xb = bytes(c.rd(b[1], end_c - b[1]))
        x1 = bytes(o.rd(b[1] + d1, end_c - b[1]))
        x2 = bytes(o.rd(b[1] + d2, end_c - b[1]))
        pre = [0]
        for p, q in zip(x1, xb):
            pre.append(pre[-1] + (p != q))
        suf = [0] * (len(xb) + 1)
        for k in range(len(xb) - 1, -1, -1):
            suf[k] = suf[k + 1] + (x2[k] != xb[k])
        cuts = [k for k in range(gap_c, imp_c - b[1] + 1, 4)
                if not any(bytes(o.rd(b[1] + k + d1, gap_o))) and not any(bytes(c.rd(b[1] + k - gap_c, gap_c)))]
        k = min(cuts, key=lambda k: (pre[k - gap_c] + suf[k], k)) if cuts else imp_c - b[1]
        return {'md_o': a[0], 'md_c': b[0], 'start_o': a[1], 'start_c': b[1], 'cut': b[1] + k, 'imp_c': imp_c,
                'end_c': end_c, 'd1': d1, 'd2': d2, 'gap_c': gap_c, 'path_o': a[2], 'path_c': b[2]}

    def rdata_growth(self):
        """How much larger our .rdata is on disk than the release's."""
        so = next(s for s in self.o.dn.sections if s.Name.rstrip(b'\0') == b'.rdata')
        sc = next(s for s in self.c.dn.sections if s.Name.rstrip(b'\0') == b'.rdata')
        return sc.SizeOfRawData - so.SizeOfRawData

    def move(self, rva):
        """How far the release's rva is in ours if it is in a section that moved whole, else 0."""
        for lo, hi, d in self.moves:
            if lo <= rva < hi:
                return d
        return 0

    def tail_delta(self, rva):
        t = self.tail
        if t and t['start_c'] <= rva < t['cut']:
            return t['d1']
        if t and t['cut'] <= rva < t['end_c']:
            return t['d2']
        return None

    def classify(self, x, y):
        """Why the release's dword x differs from our y: 'tail', an address or RVA in the moved end of .rdata;
        'moved', an address or RVA in a section that moved whole; 'bss', an address in .bss (whose layout
        differs); else None."""
        if x == y:
            return None
        for v in (y, y - self.base):  # as an RVA, as an address
            d = self.tail_delta(v)
            if d is not None and x == y + d:
                return 'tail'
        for xv, yv in ((x, y), (x - self.base, y - self.base)):
            d = self.move(xv)
            if d and yv == xv + d:
                return 'moved'
        if self.bss[0] <= y - self.base < self.bss[1] and self.bss_o[0] <= x - self.base < self.bss_o[1]:
            return 'bss'
        return None

    def unexplained(self, a, b, idx):
        """The positions in idx (where a and b differ) that no dword around them explains, and the counts of
        the dwords explained, by class."""
        done, left, counts = set(), [], collections.Counter()
        n = min(len(a), len(b))
        for i in idx:
            if i in done:
                continue
            for w in range(max(0, i - 3), i + 1):
                if w + 4 <= n:
                    cls = self.classify(int.from_bytes(a[w:w + 4], 'little'), int.from_bytes(b[w:w + 4], 'little'))
                    if cls:
                        counts[cls] += 1
                        done.update(range(w, w + 4))
                        break
            else:
                left.append(i)
        return left, counts

    @staticmethod
    def relocations(img, sec, upto=None):
        """The base relocations, as (RVA, type), of the places below upto (the release's .odata is the
        obfuscator's)."""
        raw = bytes(img.rd(sec.VirtualAddress, sec.Misc_VirtualSize))
        out, k = set(), 0
        while k + 8 <= len(raw):
            page, size = struct.unpack_from('<II', raw, k)
            if size < 8:
                break
            for j in range(k + 8, k + size, 2):
                e = struct.unpack_from('<H', raw, j)[0]
                if e >> 12 and (upto is None or page + (e & 0xFFF) < upto):
                    out.add((page + (e & 0xFFF), e >> 12))
            k += size
        return out

    def native(self, out, cmap):
        o, c, m = self.o, self.c, self.m
        out.append('Native layout:')
        # method RVAs
        n = same = 0
        first = None
        for a in range(1, self.kept['MethodDef'] + 1):
            b = m.pairs['MethodDef'].get(a)
            if b is None:
                continue
            ra, rb = o.row('MethodDef', a).Rva, c.row('MethodDef', b).Rva
            if not ra and not rb:
                continue
            if not o.row('MethodDef', a).ImplFlags.miNative and ra and self.v.proxy_target(a) is not None:
                continue  # its stub moved; the body is compared above
            n += 1
            if ra == rb:
                same += 1
            elif first is None:
                first = (a, b, ra, rb)
        out.append('  method RVAs: %d of %d the same' % (same, n))
        if first:
            msg = 'first different: %s at %#x, ours (%s) at %#x' % (self.r.name('MethodDef', first[0]), first[2],
                                                                     c.name('MethodDef', first[1]), first[3])
            out.append('    ' + msg)
            self.issue('native', 'method RVAs: ' + msg)
        # field RVAs
        n = same = 0
        first = None
        rows = sorted((rva, f) for f, rva in o.fieldrva.items() if f <= self.kept['Field'])
        lo, hi = self.bss
        for rva, a in rows:
            b = m.pairs['Field'].get(a)
            n += 1
            rb = c.fieldrva.get(b) if b else None
            if rb == rva:
                same += 1
            elif rb is not None and self.move(rva) and rb == rva + self.move(rva):
                same += 1
                self.moved_fields += 1
            elif rb is not None and self.bss_o[0] <= rva < self.bss_o[1] and lo <= rb < hi:
                self.bss_fields.append((a, rva, b, rb))
            elif first is None:
                first = (a, b, rva, rb)
        out.append('  global (FieldRVA) addresses: %d of %d the same%s%s' % (
            same, n, ' (%d of them moved with their section)' % self.moved_fields if self.moved_fields else '',
            '; %d zero-filled ones (.bss) elsewhere, below' % len(self.bss_fields) if self.bss_fields else ''))
        if first:
            msg = 'first different (by address): %s at %#x, ours (%s) at %s' % (
                self.r.name('Field', first[0]), first[2], c.name('Field', first[1]) if first[1] else '-',
                '%#x' % first[3] if first[3] is not None else '-')
            out.append('    ' + msg)
            self.issue('native', 'globals: ' + msg)
        # vtfixups
        va, vb = Verifier.vtfixup_tokens(o), Verifier.vtfixup_tokens(c)
        sa = [(s + self.move(s), self.mapdef('o', ('def', 'MethodDef', t & 0xFFFFFF))) for s, t in va]
        sb = [(s, self.mapdef('c', ('def', 'MethodDef', t & 0xFFFFFF))) for s, t in vb]
        eq = sum(1 for x, y in zip(sa, sb) if x == y)
        out.append('  vtfixup slots: release %d, ours %d; same slot address and method %d%s' % (
            len(sa), len(sb), eq, ' (the slots moved with their section)' if any(self.move(s) for s, _ in va) else ''))
        d = next((k for k, (x, y) in enumerate(zip(sa, sb)) if x != y), None)
        if d is None and len(sa) != len(sb):
            d = min(len(sa), len(sb))
        if d is not None:
            x = sa[d] if d < len(sa) else None
            y = sb[d] if d < len(sb) else None
            msg = 'first different slot %d: release %s, ours %s' % (
                d, '%#x %s' % (x[0], self.show(x[1])) if x else '-', '%#x %s' % (y[0], self.show(y[1])) if y else '-')
            out.append('    ' + msg)
            self.issue('native', 'vtfixups: ' + msg)
        self.sections(out, cmap)
        if self.bss_fields or self.bss_pointers or self.bss_sizes:
            a, rva, b, rb = min(self.bss_fields, key=lambda x: x[1]) if self.bss_fields else (None, 0, None, 0)
            msg = ('.bss layout: %d zero-filled globals at other addresses than the release\'s%s, and with them %d '
                   'addresses of .bss in the CRT\'s code and data%s. The compiler also gives each local of a managed '
                   'function dead storage in its unit\'s .bss, in an order its internal counters give '
                   '(docs/DECOMPILATION.md, ".bss")' % (
                       len(self.bss_fields), ' (first: %s at %#x, ours (%s) at %#x)' % (
                           self.r.name('Field', a), rva, c.name('Field', b), rb) if a else '', self.bss_pointers,
                       '; .bss %#x bytes, ours %#x' % self.bss_sizes if self.bss_sizes else ''))
            out.append('  ' + msg)
            # Known as far as phase E left it: 28 globals at most, .bss at most 0x40 bytes off the release's size.
            # The layout moves with nearly every detail of how cl is invoked and what it compiles (the source's
            # path spelling, forced #usings, names, how a delegate is written: docs/DECOMPILATION.md, ".bss").
            # The CRT's .bss follows where ours ends, so the count of its addresses isn't a measure.
            self.known_or_issue('native', msg, len(self.bss_fields) <= 28 and
                                (not self.bss_sizes or abs(self.bss_sizes[1] - self.bss_sizes[0]) <= 0x40))
        out.append('')

    def explained_ranges(self, img, side):
        rng = []
        cl = img.dn.net.struct
        dd = img.dn.OPTIONAL_HEADER.DATA_DIRECTORY
        rng.append((cl.MetaDataRva, cl.MetaDataRva + cl.MetaDataSize, 'metadata'))
        if cl.StrongNameSignatureSize:
            rng.append((cl.StrongNameSignatureRva, cl.StrongNameSignatureRva + cl.StrongNameSignatureSize,
                        'strong-name signature'))
        rng.append((dd[14].VirtualAddress, dd[14].VirtualAddress + dd[14].Size, 'CLR header'))
        if cl.ResourcesSize:
            rng.append((cl.ResourcesRva, cl.ResourcesRva + cl.ResourcesSize, 'resources'))
        if dd[6].Size:
            rng.append((dd[6].VirtualAddress, dd[6].VirtualAddress + dd[6].Size, 'debug directory'))
            raw = bytes(img.rd(dd[6].VirtualAddress, dd[6].Size))
            for k in range(0, len(raw), 28):
                size, rva = struct.unpack_from('<II', raw, k + 16)
                rng.append((rva, rva + size, 'debug data (PDB path and signature)'))
        for rid, row in enumerate(img.rows('MethodDef'), 1):
            if row.Rva and not row.ImplFlags.miNative:
                b = img.body(rid)
                rng.append((b.rva, b.end, 'IL bodies'))
        for s, t in Verifier.vtfixup_tokens(img):
            rng.append((s, s + 4, 'vtfixup slots (tokens)'))
        rng.sort()
        return rng

    def sections(self, out, cmap):
        o, c = self.o, self.c
        ex_o, ex_c = self.explained_ranges(o, 'o'), self.explained_ranges(c, 'c')

        # a sweep: mark explained bytes per side
        def mask(img, rng):
            marks = {}
            for s in img.dn.sections:
                marks[s.VirtualAddress] = bytearray(s.SizeOfRawData)
            for lo, hi, w in rng:
                for s in img.dn.sections:
                    a, b = max(lo, s.VirtualAddress), min(hi, s.VirtualAddress + s.SizeOfRawData)
                    if a < b:
                        mk = marks[s.VirtualAddress]
                        mk[a - s.VirtualAddress:b - s.VirtualAddress] = b'\1' * (b - a)
            return marks

        t = self.tail
        if t:
            ex_o.append((t['md_o'], t['start_o'], 'CodeView record'))
            ex_c.append((t['md_c'], t['start_c'], 'CodeView record'))
            clo, clc = o.dn.net.struct, c.dn.net.struct
            md, rs = clo.MetaDataSize - clc.MetaDataSize, clo.ResourcesSize - clc.ResourcesSize
            out.append('  the end of .rdata after the metadata is ours moved by %s (by %s from %#x on, ours): %s%s, and '
                       'the CodeView record carries the build\'s PDB path (the release\'s %s, ours %s)' % (
                           hexs(t['d1']), hexs(t['d2']), t['cut'],
                           'the release\'s metadata is %#x bytes larger (the obfuscator rewrote it in place, larger)' % md
                           if md >= 0 else 'our metadata is %#x bytes larger (our names are longer than the '
                           'obfuscator\'s)' % -md,
                           '' if not rs else ', and the managed resources before it %#x bytes larger in %s' % (
                               abs(rs), 'the release' if rs > 0 else 'ours (longer component names)'),
                           t['path_o'], t['path_c']))
        if self.moves:
            names = [s.Name.rstrip(b'\0').decode() for s in o.dn.sections
                     if any(lo == s.VirtualAddress for lo, _, _ in self.moves)]
            ro = next(s for s in o.dn.sections if s.Name.rstrip(b'\0') == b'.rdata')
            rc = next(s for s in c.dn.sections if s.Name.rstrip(b'\0') == b'.rdata')
            out.append('  sections moved whole: %s, by %s in ours (.rdata is %#x bytes larger, %#x on disk), compared '
                       'where they are, with the addresses and RVAs of them moved with them' % (
                           ', '.join(names), ', '.join(sorted({'%#x' % d for _, _, d in self.moves})),
                           rc.Misc_VirtualSize - ro.Misc_VirtualSize, rc.SizeOfRawData - ro.SizeOfRawData))
        mo, mc = mask(o, ex_o), mask(c, ex_c)
        # base relocations: the same places (ours in the moved end of .rdata moved with it)
        so = next((s for s in o.dn.sections if s.Name.rstrip(b'\0') == b'.reloc'), None)
        sc = next((s for s in c.dn.sections if s.Name.rstrip(b'\0') == b'.reloc'), None)
        odata = next((s.VirtualAddress for s in o.dn.sections if s.Name.rstrip(b'\0') == b'.odata'), None)
        if so and sc:
            ra = {(r + self.move(r), k) for r, k in self.relocations(o, so, odata)}
            rb = {(r + (self.tail_delta(r) or 0), k) for r, k in self.relocations(c, sc)}
            out.append('  base relocations: release %d (the obfuscator\'s section\'s left out), ours %d; the same '
                       'places %d' % (len(ra), len(rb), len(ra & rb)))
            self.relocs_same = ra == rb
            if ra == rb:
                mo[so.VirtualAddress][:] = b'\1' * len(mo[so.VirtualAddress])
                mc[sc.VirtualAddress][:] = b'\1' * len(mc[sc.VirtualAddress])
            else:
                x = min(ra ^ rb)
                self.issue('native', 'base relocations: %d of the release\'s, %d of ours not in the other; first at '
                           '%#x (%s)' % (len(ra - rb), len(rb - ra), x[0], 'release' if x in ra else 'ours'))
        out.append('  image bytes at the same RVA (the moved end of .rdata and sections moved whole at their places), '
                   'outside metadata, IL bodies, resources, signature and debug data:')
        for s in o.dn.sections:
            name = s.Name.rstrip(b'\0').decode()
            if name == '.odata':
                out.append('    %-7s the obfuscator\'s (its methods and string table)' % name)
                continue
            sc = next((x for x in c.dn.sections if x.Name == s.Name), None)
            if sc is None or sc.VirtualAddress != s.VirtualAddress + self.move(s.VirtualAddress):
                msg = 'section %s at %#x: not at the same address in ours' % (name, s.VirtualAddress)
                out.append('    ' + msg)
                self.issue('native', msg)
                continue
            a = o.data[s.PointerToRawData:s.PointerToRawData + s.SizeOfRawData]
            b = c.data[sc.PointerToRawData:sc.PointerToRawData + sc.SizeOfRawData]
            ka, kb = mo[s.VirtualAddress], mc[sc.VirtualAddress]
            n = min(len(a), len(b))
            moved = t and sc.VirtualAddress <= t['start_c'] < sc.VirtualAddress + sc.SizeOfRawData  # ours has the tail
            if moved:  # up to the metadata's end at the same RVA; the moved end below
                n = min(n, min(t['md_o'], t['md_c']) - s.VirtualAddress)
            bad = [i for i in range(n) if a[i] != b[i] and not ka[i] and not (i < len(kb) and kb[i])]
            bad, counts = self.unexplained(a, b, bad)
            if moved:
                v = s.VirtualAddress
                for lo_c, hi_c, d in ((t['start_c'], t['cut'] - t['gap_c'], t['d1']), (t['cut'], t['end_c'], t['d2'])):
                    xa = a[lo_c + d - v:hi_c + d - v]
                    xb = b[lo_c - v:hi_c - v]
                    left, c2 = self.unexplained(xa, xb, [i for i in range(len(xb)) if i >= len(xa) or xa[i] != xb[i]])
                    bad += [lo_c - v + i for i in left]
                    counts += c2
                # the padding at the cut, the release's or ours: zeros
                bad += [i for i in range(t['cut'] + t['d1'] - v, t['cut'] + t['d2'] - v) if a[i]]
                bad += [i for i in range(t['cut'] - t['gap_c'] - v, t['cut'] - v) if b[i]]
                bad.sort()
            self.bss_pointers += counts['bss']
            if counts['tail']:
                out.append('    %-7s %d addresses and RVAs of the moved end of .rdata, moved with it' % (name, counts['tail']))
            if counts['moved']:
                out.append('    %-7s %d addresses and RVAs of the sections moved whole, moved with them' % (name, counts['moved']))
            first = s.VirtualAddress + bad[0] if bad else None
            dc = sc.VirtualAddress - s.VirtualAddress  # where ours is
            dump = os.environ.get('MATCH_PROGRAM_DUMP')
            if dump:  # the unexplained differing bytes, as runs (dwords around them), with our symbol
                with open(os.path.join(dump, 'section%s.txt' % name), 'w', encoding='utf-8') as f:
                    k = 0
                    while k < len(bad):
                        j = k
                        while j + 1 < len(bad) and bad[j + 1] - bad[j] <= 4:
                            j += 1
                        lo, hi = bad[k] & ~3, (bad[j] | 3) + 1
                        f.write('%#x %s %s%s\n' % (s.VirtualAddress + lo, bytes(a[lo:hi]).hex(), bytes(b[lo:hi]).hex(),
                                                   self.where(s.VirtualAddress + lo, cmap, s.VirtualAddress + lo + dc)))
                        k = j + 1
            sizes = '' if (s.Misc_VirtualSize, s.SizeOfRawData) == (sc.Misc_VirtualSize, sc.SizeOfRawData) else \
                ' (size %#x/%#x, ours %#x/%#x)' % (s.Misc_VirtualSize, s.SizeOfRawData, sc.Misc_VirtualSize, sc.SizeOfRawData)
            if moved and s.Misc_VirtualSize - sc.Misc_VirtualSize == t['d2']:
                sizes = ''  # the moved end (on disk, rounded up to the file alignment)
            if name == '.data' and sizes and s.SizeOfRawData == sc.SizeOfRawData:
                # the initialized data the same size, the zero-filled end (.bss) not: the .bss layout's
                self.bss_sizes = (s.VirtualAddress + s.Misc_VirtualSize - self.bss_o[0], self.bss[1] - self.bss[0])
                sizes = ''
            if name == '.reloc' and sizes and self.relocs_same:
                sizes = ''  # the same places, in other page blocks where the end of .rdata moved
            out.append('    %-7s %#08x: %7d unexplained differing bytes%s%s%s' % (
                name, s.VirtualAddress, len(bad), ' (ours at %#x)' % sc.VirtualAddress if dc else '', sizes,
                ', first at %#x%s' % (first, self.where(first, cmap, first + dc)) if bad else ''))
            if bad or sizes:
                self.issue('native', 'section %s: %d differing bytes%s%s' % (
                    name, len(bad), sizes, ', first at %#x%s' % (first, self.where(first, cmap, first + dc)) if bad else ''))
        for s in c.dn.sections:
            if not any(x.Name == s.Name for x in o.dn.sections):
                name = s.Name.rstrip(b'\0').decode()
                msg = 'section %s at %#x only in ours' % (name, s.VirtualAddress)
                out.append('    ' + msg)
                self.issue('native', msg)

    def where(self, rva, cmap, rva_c=None):
        """What is at rva: the release's global or method there (by the reference's names), and our symbol (at
        rva_c, where ours is in a section that moved whole)."""
        if rva_c is None:
            rva_c = rva
        r = self.r
        best = None
        for f, frva in r.fieldrva.items():
            if frva <= rva and (best is None or frva > best[0]):
                best = (frva, 'Field', f)
        for i, row in enumerate(r.rows('MethodDef'), 1):
            if row.Rva and row.Rva <= rva and (best is None or row.Rva > best[0]):
                best = (row.Rva, 'MethodDef', i)
        s = ''
        if best and rva - best[0] < 0x10000:
            s = ' (release: %s+%#x' % (r.name(best[1], best[2]), rva - best[0])
            s += '; ours: %s)' % cmap.at(rva_c) if cmap else ')'
        elif cmap:
            s = ' (ours: %s)' % cmap.at(rva_c)
        return s

    def headers(self, out):
        """The PE headers and the linker's rich header (a count of the objects linked, by tool and build)."""
        o, c = self.o, self.c
        out.append('Headers:')
        for f in ('Machine', 'Characteristics', 'NumberOfSections'):
            x, y = getattr(o.dn.FILE_HEADER, f), getattr(c.dn.FILE_HEADER, f)
            if x != y and not (f == 'NumberOfSections' and x == y + 1):
                self.issue('headers', '%s %#x, ours %#x' % (f, x, y))
        explained = {'TimeDateStamp', 'CheckSum', 'SizeOfCode', 'SizeOfImage'}
        diff = []
        for f in ('MajorLinkerVersion', 'MinorLinkerVersion', 'SizeOfCode', 'SizeOfInitializedData',
                  'SizeOfUninitializedData', 'AddressOfEntryPoint', 'BaseOfCode', 'BaseOfData', 'ImageBase',
                  'SectionAlignment', 'FileAlignment', 'MajorOperatingSystemVersion', 'MinorOperatingSystemVersion',
                  'MajorSubsystemVersion', 'MinorSubsystemVersion', 'SizeOfImage', 'SizeOfHeaders', 'CheckSum',
                  'Subsystem', 'DllCharacteristics', 'SizeOfStackReserve', 'SizeOfStackCommit',
                  'SizeOfHeapReserve', 'SizeOfHeapCommit'):
            x, y = getattr(o.dn.OPTIONAL_HEADER, f), getattr(c.dn.OPTIONAL_HEADER, f)
            if x != y:
                diff.append(f)
                if f == 'SizeOfInitializedData' and y - x == self.rdata_growth():
                    out.append('  SizeOfInitializedData %#x, ours %#x: .rdata is %#x bytes larger on disk in ours' % (
                        x, y, y - x))
                    diff.pop()
                elif f not in explained:
                    self.issue('headers', '%s %#x, ours %#x' % (f, x, y))
        out.append('  PE header: time stamp %s (the time of the build); %s' % (
            'the same' if o.dn.FILE_HEADER.TimeDateStamp == c.dn.FILE_HEADER.TimeDateStamp else 'differs',
            'the rest the same' if not diff else 'differs in %s (the obfuscator\'s added section, .odata, and the '
            'checksum it wrote)' % ', '.join(diff) if set(diff) <= explained else 'differs in ' + ', '.join(diff)))

        def rich(img):
            r = img.dn.parse_rich_header()
            v = r['values'] if r else []
            return collections.OrderedDict(((v[k] >> 16, v[k] & 0xFFFF), v[k + 1]) for k in range(0, len(v), 2))
        ra, rb = rich(o), rich(c)
        # libusb0.lib, the import library: the release's came with libusb-win32, made by VC6's lib (6.00.8447)
        lib_o, lib_c = ra.get((0x04, 8447)), rb.get((0x5D, 3077))
        rest_o = {k: v for k, v in ra.items() if k != (0x04, 8447)}
        rest_c = {k: v for k, v in rb.items() if not (k == (0x5D, 3077) and v == lib_o)}
        out.append('  rich header: %d entries, ours %d%s' % (
            len(ra), len(rb), '; the release\'s libusb0.lib (%d objects) is libusb-win32\'s, made by VC6\'s lib '
            '6.00.8447, ours by lib 7.10 (src\\JungleFlasher\\libusb0.def): not counted' % lib_o if lib_o and lib_o == lib_c else ''))
        for k in sorted(set(rest_o) | set(rest_c)):
            if rest_o.get(k) != rest_c.get(k):
                msg = 'rich header: tool %#x build %d, release %s objects, ours %s%s' % (
                    k[0], k[1], rest_o.get(k, 0), rest_c.get(k, 0),
                    ' (C++ objects, cl 13.10.3077: the release has units that add nothing else to the image, '
                    'one of them the template\'s stdafx.cpp)' if k == (0x60, 3077) else '')
                out.append('  ' + msg)
                # Known: the release's two units that compile to nothing (one fits the template's stdafx.cpp).
                self.known_or_issue('headers', msg,
                                    k == (0x60, 3077) and 0 < rest_o.get(k, 0) - rest_c.get(k, 0) <= 2)
        out.append('')

    def designer_renames(self):
        """{our form's full name: {the reference's component name: ours}}, from the strings of the paired
        InitializeComponent bodies (a component's Name, its resources' names "name.Property"), where they
        differ; None for a form whose strings don't pair up one to one."""
        if hasattr(self, '_designer_renames'):
            return self._designer_renames
        r, c, m = self.r, self.c, self.m
        out = {}
        for a, b in m.pairs['MethodDef'].items():
            if str(r.row('MethodDef', a).Name) != 'InitializeComponent' or not r.row('MethodDef', a).Rva:
                continue
            sa = [r.us(v & 0xFFFFFF) for _, n, k, v, _ in cil.decode(r.body(a).code) if n == 'ldstr']
            sb = [c.us(v & 0xFFFFFF) for _, n, k, v, _ in cil.decode(c.body(b).code) if n == 'ldstr']
            owner = c.method_owner[b]
            form = c.name('TypeDef', owner)
            mp = {}
            ok = len(sa) == len(sb)
            for x, y in zip(sa, sb) if ok else ():
                if x == y:
                    continue
                px, sx = (x.split('.', 1) + [''])[:2]
                py, sy = (y.split('.', 1) + [''])[:2]
                if sx != sy or mp.get(px, py) != py:
                    ok = False
                    break
                mp[px] = py
            out[form] = mp if ok else None
        self._designer_renames = out
        return out

    def assembly(self, out):
        o, r, c = self.o, self.r, self.c
        out.append('Assembly:')
        ao, ac = o.row('Assembly', 1), c.row('Assembly', 1)

        def version_attr(img, side):  # the AssemblyVersionAttribute's string
            for j in range(1, len(img.rows('CustomAttribute')) + 1):
                x = self.row_canon(img, side, 'CustomAttribute', j)
                if 'AssemblyVersionAttribute' in repr(x[1]) and isinstance(x[-1], bytes) and len(x[-1]) > 3:
                    return x[-1][3:3 + x[-1][2]].decode('utf-8')
            return None
        va, vc = version_attr(o, 'o'), version_attr(c, 'c')
        stamped = va is not None and va == vc and va.endswith('*')

        def built(build, revision):  # "1.0.*": days since 2000-01-01 and half the seconds since midnight
            import datetime
            t = datetime.datetime(2000, 1, 1) + datetime.timedelta(days=build, seconds=2 * revision)
            return t.strftime('%Y-%m-%d %H:%M:%S')
        if stamped and (ao.BuildNumber, ao.RevisionNumber) != (ac.BuildNumber, ac.RevisionNumber):
            out.append('  assembly version %d.%d.%d.%d, ours %d.%d.%d.%d: AssemblyVersion("%s"), whose build and revision '
                       'the linker takes from the time of the build (the release\'s %s, ours %s, local time)' % (
                           ao.MajorVersion, ao.MinorVersion, ao.BuildNumber, ao.RevisionNumber, ac.MajorVersion,
                           ac.MinorVersion, ac.BuildNumber, ac.RevisionNumber, va,
                           built(ao.BuildNumber, ao.RevisionNumber), built(ac.BuildNumber, ac.RevisionNumber)))
        for f in ('Name', 'MajorVersion', 'MinorVersion', 'BuildNumber', 'RevisionNumber', 'HashAlgId', 'Culture'):
            x, y = getattr(ao, f), getattr(ac, f)
            x, y = str(x) if f in ('Name', 'Culture') else x, str(y) if f in ('Name', 'Culture') else y
            if stamped and f in ('BuildNumber', 'RevisionNumber'):
                continue
            if x != y:
                msg = 'assembly %s %s, ours %s' % (f, x, y)
                out.append('  ' + msg)
                self.issue('assembly', msg)
        if ao.struct.Flags != ac.struct.Flags:
            msg = 'assembly flags %#x, ours %#x' % (ao.struct.Flags, ac.struct.Flags)
            out.append('  ' + msg)
            self.issue('assembly', msg)
        pk_o = bytes(ao.PublicKey.value) if ao.PublicKey else b''
        pk_c = bytes(ac.PublicKey.value) if ac.PublicKey else b''
        out.append('  public key: %s' % ('the same' if pk_o == pk_c else '%d bytes, ours %d bytes (%s)' % (
            len(pk_o), len(pk_c), 'the signing key' if pk_c else 'ours is not signed')))
        if len(pk_o) != len(pk_c):
            self.issue('assembly', 'public key %d bytes, ours %d' % (len(pk_o), len(pk_c)))
        mo, mc = str(o.row('Module', 1).Name), str(c.row('Module', 1).Name)
        if mo != mc:
            msg = 'module name %s, ours %s' % (mo, mc)
            out.append('  ' + msg)
            self.issue('assembly', msg)
        for i, (x, y) in enumerate(zip(o.rows('AssemblyRef'), c.rows('AssemblyRef')), 1):
            hx = bytes(x.HashValue.value) if x.HashValue else b''
            hy = bytes(y.HashValue.value) if y.HashValue else b''
            if hx != hy:
                # the linker hashes the referenced assembly as the build machine has it: the author's .NET
                # Framework 1.1 had another update of mscorlib.dll and System.dll than the VM's
                msg = 'assembly reference %s: hash %s, ours %s: the build machine\'s copy of the referenced assembly, ' \
                      'not counted' % (x.Name, hx.hex()[:16], hy.hex()[:16])
                out.append('  ' + msg)
        # resources, against the reference (jfref restored the names)
        def blobs(img):
            cl = img.dn.net.struct
            res = []
            for row in img.rows('ManifestResource'):
                if row.Implementation and row.Implementation.table is not None and row.Implementation.row_index:
                    res.append((str(row.Name), row.struct.Flags, None))
                    continue
                n = struct.unpack('<I', img.rd(cl.ResourcesRva + row.Offset, 4))[0]
                res.append((str(row.Name), row.struct.Flags, bytes(img.rd(cl.ResourcesRva + row.Offset + 4, n))))
            return res
        # a form's resources are named after its class, whose namespace (ns0) is the obfuscator's: the
        # reference's name is compared as the name of our class paired with it
        def fullname(img, rid):
            row = img.row('TypeDef', rid)
            return '%s.%s' % (row.TypeNamespace, row.TypeName) if str(row.TypeNamespace) else str(row.TypeName)
        ours = {fullname(r, a): fullname(c, b) for a, b in self.m.pairs['TypeDef'].items()}
        ra = []
        for name, flags, data in blobs(r):
            if name.endswith('.resources') and name[:-len('.resources')] in ours:
                name = ours[name[:-len('.resources')]] + '.resources'
            ra.append((name, flags, data))
        rc = blobs(c)
        same = sum(1 for x, y in zip(ra, rc) if x == y)
        out.append('  manifest resources: reference %d, ours %d; same name, flags and content in the same place %d'
                   % (len(ra), len(rc), same))
        for k in range(max(len(ra), len(rc))):
            x = ra[k] if k < len(ra) else None
            y = rc[k] if k < len(rc) else None
            if x and y and x != y and x[:2] == y[:2] and x[2] and y[2]:
                renamed = resources_renamed(x[2], y[2], self.designer_renames().get(y[0][:-len('.resources')], {}))
                if renamed:
                    msg = 'resource %d, %s: the same entries apart from %d of its %d components\' names (their ' \
                          'design-time entries and resources, renamed with their fields: tools/renames.tsv)' % (
                              k + 1, x[0], renamed[0], renamed[1])
                    out.append('    ' + msg)
                    self.renamed.append(('assembly', msg))
                    continue
            if x != y:
                msg = 'resource %d: reference %s, ours %s' % (k + 1, '%s (%d bytes)' % (x[0], len(x[2] or b'')) if x else '-',
                                                             '%s (%d bytes%s)' % (y[0], len(y[2] or b''), '' if not x or x[0] != y[0] else ', different content') if y else '-')
                out.append('    ' + msg)
                self.issue('assembly', msg)
        out.append('')


def hexs(v):
    """A signed hex number."""
    return '-%#x' % -v if v < 0 else '%#x' % v


def resource_entries(data):
    """A .resources file's entries (ResourceReader, version 1 or 2): {name: (type name, the value's bytes)}."""
    def u32(k):
        return struct.unpack_from('<I', data, k)[0]

    def i7(k):  # a 7-bit encoded int
        v = shift = 0
        while True:
            b = data[k]
            k += 1
            v |= (b & 0x7F) << shift
            shift += 7
            if not b & 0x80:
                return v, k
    if u32(0) != 0xBEEFCACE:
        return None
    k = 12 + u32(8)
    n, ntypes = u32(k + 4), u32(k + 8)
    k += 12
    types = []
    for _ in range(ntypes):
        ln, k = i7(k)
        types.append(data[k:k + ln].decode('utf-8'))
        k += ln
    k = (k + 7) & ~7  # padded to 8 bytes
    positions = struct.unpack_from('<%dI' % n, data, k + 4 * n)
    data_start = u32(k + 8 * n)
    names_start = k + 8 * n + 4
    entries = []
    for pos in positions:
        ln, j = i7(names_start + pos)
        entries.append((data[j:j + ln].decode('utf-16-le'), struct.unpack_from('<I', data, j + ln)[0]))
    offsets = sorted(off for _, off in entries) + [len(data) - data_start]
    out = {}
    for name, off in entries:
        end = offsets[bisect.bisect_right(offsets, off)]
        ti, j = i7(data_start + off)
        out[name] = (types[ti] if ti < len(types) else ti, bytes(data[j:data_start + end]))
    return out


def resources_renamed(a, b, known):
    """If .resources b is a with some components renamed (each component's entries "name.Property" all moved
    to one new name, with the same types and values), (how many were renamed, how many there are); else None.
    known: {a's component name: b's}, the renames the designer code shows (its Name and resource strings),
    whose entries must match exactly; the rest (components without a Name, such as menu items, whose
    design-time entries alone carry their names) are matched by their entries."""
    ea, eb = resource_entries(a), resource_entries(b)
    if ea is None or eb is None or known is None:
        return None

    def groups(e):
        g, rest = collections.defaultdict(dict), {}
        for name, v in e.items():
            if '.' in name and not name.startswith('$this.'):
                prefix, prop = name.split('.', 1)
                g[prefix][prop] = v
            else:
                rest[name] = v
        return g, rest
    ga, ra = groups(ea)
    gb, rb = groups(eb)
    if ra != rb:
        return None
    n = len(ga)
    renamed = 0
    for x, y in known.items():
        if x not in ga or y not in gb:
            continue  # a string that names no component with entries
        if ga.pop(x) != gb.pop(y):
            return None
        renamed += x != y
    sig = lambda g: collections.Counter(tuple(sorted(v.items())) for v in g.values())
    if sig(ga) != sig(gb):
        return None
    renamed += sum(1 for p in ga if p not in gb)
    return (renamed, n) if renamed else None


class MapFile:
    def __init__(self, path):
        self.syms = []
        self.groups = []  # (section number, offset, size, name): the map's section groups, e.g. .bss
        base = 0x400000
        for line in open(path, encoding='latin1'):
            p = line.split()
            if len(p) >= 3 and ':' in p[0] and len(p[0]) == 13 and p[1].endswith('H') and p[2].startswith('.'):
                try:
                    self.groups.append((int(p[0][:4], 16), int(p[0][5:], 16), int(p[1][:-1], 16), p[2]))
                except ValueError:
                    pass
                continue
            if len(p) >= 3 and ':' in p[0] and len(p[0]) == 13:
                try:
                    va = int(p[2], 16)
                except ValueError:
                    continue
                self.syms.append((va - base, p[1], p[-1]))
        self.syms.sort()

    def at(self, rva):
        k = bisect.bisect_right(self.syms, (rva, '\xff')) - 1
        if k < 0:
            return '?'
        a, n, obj = self.syms[k]
        return '%s+%#x in %s' % (n, rva - a, obj)


def main():
    if len(sys.argv) not in (6, 7):
        sys.exit(__doc__)
    o, r, c = Image(sys.argv[1], 'o'), Image(sys.argv[2], 'r'), Image(sys.argv[3], 'c')
    m = pair(r, c, sys.argv[4])
    cmap = MapFile(sys.argv[6]) if len(sys.argv) == 7 else None
    p = Program(o, r, c, m)
    p.prepare(cmap)
    n = p.leftovers()
    reach = p.release_reach()
    out = ['Whole program: %s' % sys.argv[3], 'against the release %s' % sys.argv[1],
           'and the reference %s (names, resources)' % sys.argv[2], '']
    body = []
    p.definitions(body)
    p.rows(body, reach)
    p.bodies(body, reach)
    p.native(body, cmap)
    p.headers(body)
    p.assembly(body)
    total = sum(len(v) for v in p.issues.values())
    out.append('Summary: %s%s%s. Differences by area: %s.' % (
        'IDENTICAL to the release apart from what the obfuscator, the signing key, the build paths and times and '
        'the build machine did' if not total else '%d differences' % total,
        ', and %d known differences (listed at the end, not counted)' % len(p.known) if p.known else '',
        ', and %d from the readable names (listed at the end, not counted)' % len(p.renamed) if p.renamed else '',
        ', '.join('%s %d' % (k, len(v)) for k, v in p.issues.items()) or 'none'))
    out.append('Definitions paired by position among those no code reaches: %s' % (
        ', '.join('%s %d' % kv for kv in n.items()) or 'none'))
    out.append('')
    out += body
    out.append('Differences:')
    for k, v in p.issues.items():
        for msg in v:
            out.append('  [%s] %s' % (k, msg))
    if not total:
        out.append('  none')
    if p.known:
        out.append('')
        out.append('Known differences (docs/DECOMPILATION.md, phase C; not counted):')
        for k, msg in p.known:
            out.append('  [%s] %s' % (k, msg))
    if p.renamed:
        out.append('')
        out.append('From the readable names (tools/renames.tsv; not counted):')
        for k, msg in p.renamed:
            out.append('  [%s] %s' % (k, msg))
    with open(sys.argv[5], 'w', encoding='utf-8') as f:
        f.write('\n'.join(out) + '\n')
    print('\n'.join(out[:6]))
    sys.exit(1 if total else 0)


if __name__ == '__main__':
    main()
