#!/usr/bin/env python3
"""Check source we wrote against the reference: is its compiled IL JungleFlasher's?

usage: match_il.py <reference.exe> <candidate.exe> <pairs.txt> <report.txt> [<renames.tsv>]

<candidate.exe> is built from our MC++ source with VS .NET 2003 (src\\JungleFlasher.sln). <pairs.txt> says which
definition of the candidate is which in the reference, one per line:

    <Module>::GetTime = <Module>::smethod_6
    JungleFlasher.Job_history = ns0.Job_history
    <Module> = <Module>

(the last pairs the global functions and globals of equal names, e.g. stubs that keep the reference's).

Names are as this tool prints them (Namespace.Type, Type::member; overloads get #2, #3 in declaration
order). A paired type pairs its members with equal names. From there the pairing grows the way
verify_reference.py's does: a call, field access or signature that names one of the program's own
definitions pairs it with the one in the same place on the other side, and that pair is compared in turn.
The names themselves are never compared, so our names don't have to be the original ones.

Compared for each pair:

* methods: flags, signature, parameter flags and marshaling, whether it has a vtfixup slot; for bodies,
  every instruction at the same offset with the operands resolved (strings by content, framework
  references by full name, the program's own definitions by pairing), max stack, init locals, the locals
  signature, exception clauses, and the raw bytes (header, code, padding, exception sections) with token
  numbers masked. Native methods (CRT functions, import thunks) by name;
* types: flags, base type, class layout, nesting; fields: flags, signature, marshaling, and for native
  globals (FieldRVA) the initial data, e.g. a string literal's bytes;
* the custom attributes on every paired definition.

A method body is MATCH when all of that agrees, i.e. it is byte for byte the reference's apart from token
numbers. A candidate body that calls PilotStub() is a STUB: written only so that the code around it compiles
(a delegate's target, a callee), so its signature is compared but not its body. Exit code 1 if anything
paired differs.

With <renames.tsv> (tools\\renames.tsv: kind, class, old name, new name), a body that is the reference's
apart from strings naming designer components we renamed is RENAMED, not DIFFERENT: each such string is the
reference's with one component's old name replaced by its new one, as the file says for that class, either
whole (the component's Name, "textBox6") or before a dot (its resources' names, "pictureBox1.Image").
Every other difference, a string included, still makes the body DIFFERENT.
"""
import collections
import difflib
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cil  # noqa: E402
from verify_reference import DEFS, Image, Verifier  # noqa: E402

STUB_MARKER = 'PilotStub'
COMPONENT_STRING = re.compile(r'([A-Za-z_]\w*)((?:\..*)?)\Z', re.S)  # a component's name, then .Resource


class Matcher:
    def __init__(self, r, c):
        self.r, self.c = r, c
        self.pairs = {t: {} for t in DEFS}  # reference rid -> candidate rid
        self.rev = {t: {} for t in DEFS}
        self.queue = collections.deque()
        self.issues = collections.defaultdict(list)  # (table, reference rid) or 'pairing' -> messages
        self.results = []  # (reference rid, candidate rid, status, detail lines)
        self.anchored_types = []
        self.stale_tokens = 0  # MATCH bodies whose finally/fault clauses carry different stale class tokens
        self.pointers = 0
        self.renames = {}  # class -> {old component name: new} (main: <renames.tsv>)
        self.renamed = collections.defaultdict(list)  # key -> the body's strings explained by self.renames
        self.vt ={side: {t & 0xFFFFFF for _, t in Verifier.vtfixup_tokens(img)} for side, img in (('r', r), ('c', c))}
        self.slots = {side: dict(Verifier.vtfixup_tokens(img)) for side, img in (('r', r), ('c', c))}
        self.relocs = {side: self.reloc_rvas(img) for side, img in (('r', r), ('c', c))}

    @staticmethod
    def read(img, rva, n):
        """n bytes at rva as loaded: past a section's raw data (uninitialized globals) the loader fills zeros."""
        s = img.sec(rva)
        if s is None:
            return None
        have = max(0, min(n, s.SizeOfRawData - (rva - s.VirtualAddress)))
        return bytes(img.rd(rva, have)) + bytes(n - have)

    @staticmethod
    def reloc_rvas(img):
        """RVAs of the image's HIGHLOW base relocations (read directly: re-parsing with pefile would drop
        dnfile's CLR data)."""
        d = img.dn.OPTIONAL_HEADER.DATA_DIRECTORY[5]
        raw = bytes(img.rd(d.VirtualAddress, d.Size)) if d.Size else b''
        out, p = set(), 0
        while p + 8 <= len(raw):
            page, size = struct.unpack_from('<II', raw, p)
            if size < 8:
                break
            for k in range(p + 8, p + size, 2):
                e = struct.unpack_from('<H', raw, k)[0]
                if e >> 12 == 3:
                    out.add(page + (e & 0xFFF))
            p += size
        return out

    def pointer(self, img, side, rva):
        """What a relocated pointer in data points to, in comparable form: a managed method through its
        vtfixup thunk (`jmp [slot]`), a native method, a native global, or else the raw target."""
        base = img.dn.OPTIONAL_HEADER.ImageBase
        target = int.from_bytes(img.rd(rva, 4), 'little') - base
        code = bytes(img.rd(target, 6)) if img.sec(target) else b''
        if code[:2] == b'\xff\x25':
            slot = int.from_bytes(code[2:], 'little') - base
            tok = self.slots[side].get(slot)
            if tok is not None:
                return ('def', 'MethodDef', tok & 0xFFFFFF)
        for rid, m in enumerate(img.rows('MethodDef'), 1):
            if m.Rva == target and m.ImplFlags.miNative:
                return ('native', str(m.Name))
        for f, frva in img.fieldrva.items():
            if frva == target:
                return ('def', 'Field', f)
        return ('target?', hex(target))

    # ---- pairing
    def bind(self, table, a, b, where):
        pm, rm = self.pairs[table], self.rev[table]
        if a in pm or b in rm:
            if pm.get(a) == b:
                return True
            self.issues['pairing'].append('%s: %s %s is paired with %s, %s with %s' % (
                where, table, self.r.name(table, a), self.c.name(table, pm[a]) if a in pm else '-',
                self.c.name(table, b), self.r.name(table, rm[b]) if b in rm else '-'))
            return False
        pm[a], rm[b] = b, a
        self.queue.append((table, a, b))
        return True

    def unify(self, x, y, key, where):
        if isinstance(x, tuple) and isinstance(y, tuple):
            if len(x) == 3 and len(y) == 3 and x[0] == 'def' and y[0] == 'def':
                if x[1] != y[1]:
                    self.issues[key].append('%s: %s vs %s' % (where, self.show(x, 'r'), self.show(y, 'c')))
                    return False
                return self.bind(x[1], x[2], y[2], where)
            if len(x) != len(y):
                self.issues[key].append('%s: %s vs %s' % (where, self.show(x, 'r'), self.show(y, 'c')))
                return False
            ok = True
            for a, b in zip(x, y):
                if not self.unify(a, b, key, where):
                    ok = False
                    break
            return ok
        if x != y:
            self.issues[key].append('%s: %s vs %s' % (where, self.show(x, 'r'), self.show(y, 'c')))
            return False
        return True

    def show(self, x, side):
        """Readable form of a canonical operand; the candidate's definitions are shown by their reference
        partner where there is one, so equal operands look equal in a diff."""
        img = self.r if side == 'r' else self.c
        if isinstance(x, tuple):
            if len(x) == 3 and x[0] == 'def':
                if side == 'c' and x[2] in self.rev[x[1]]:
                    return self.r.name(x[1], self.rev[x[1]][x[2]])
                return ('' if side == 'r' else 'candidate:') + img.name(x[1], x[2])
            if x and x[0] == 'str':
                return repr(x[1])
            if x and x[0] == 'typeref':
                return '[%s]%s.%s' % (x[1][1] if x[1] and x[1][0] == 'asm' else x[1], x[2], x[3])
            if x and x[0] == 'memberref':
                return '%s::%s' % (self.show(x[1], side), x[2])
            return '(' + ', '.join(self.show(e, side) for e in x) + ')'
        return repr(x)

    # ---- comparisons
    def compare(self, table, a, b):
        r, c = self.r, self.c
        ra, rb = r.row(table, a), c.row(table, b)
        key = (table, a)
        where = '%s %s / %s' % (table, r.name(table, a), c.name(table, b))
        if ra.struct.Flags != rb.struct.Flags:
            self.issues[key].append('flags %#x vs %#x' % (ra.struct.Flags, rb.struct.Flags))
        if table == 'TypeDef':
            self.unify(r.coded(ra.Extends), c.coded(rb.Extends), key, 'extends')
            if r.layout.get(a) != c.layout.get(b):
                self.issues[key].append('class layout %s vs %s' % (r.layout.get(a), c.layout.get(b)))
            ea, eb = r.enclosing.get(a), c.enclosing.get(b)
            if (ea is None) != (eb is None):
                self.issues[key].append('nesting differs')
            elif ea:
                self.bind('TypeDef', ea, eb, where + ' enclosing')
            return
        if table == 'Field':
            self.bind('TypeDef', r.field_owner[a], c.field_owner[b], where + ' owner')
            sa, sb = r.sig(ra.Signature.value, 'member'), c.sig(rb.Signature.value, 'member')
            self.unify(sa, sb, key, 'signature')
            if r.marshal.get(('Field', a)) != c.marshal.get(('Field', b)):
                self.issues[key].append('marshaling differs')
            va, vb = r.fieldrva.get(a), c.fieldrva.get(b)
            if (va is None) != (vb is None):
                self.issues[key].append('FieldRVA on one side only')
            elif va is not None:
                n = self.field_size(r, sa)
                pa = [o for o in range(0, n or 0, 4) if va + o in self.relocs['r']]
                pb = [o for o in range(0, n or 0, 4) if vb + o in self.relocs['c']]
                if n is None or n != self.field_size(c, sb):
                    self.issues[key].append('global of unknown or different size')
                elif pa != pb:
                    self.issues[key].append('pointers at offsets %s vs %s' % (pa, pb))
                elif pa:
                    # Addresses differ between images: compare what they point to, and the rest as bytes.
                    da, db = bytearray(self.read(r, va, n)), bytearray(self.read(c, vb, n))
                    for o in pa:
                        self.unify(self.pointer(r, 'r', va + o), self.pointer(c, 'c', vb + o), key, 'pointer at +%d' % o)
                        da[o:o + 4] = db[o:o + 4] = bytes(4)
                        self.pointers += 1
                    if da != db:
                        self.issues[key].append('initial data differs apart from pointers')
                elif self.read(r, va, n) != self.read(c, vb, n):
                    self.issues[key].append('initial data differs: %r vs %r' % (self.read(r, va, n)[:64], self.read(c, vb, n)[:64]))
            return
        # MethodDef
        self.bind('TypeDef', r.method_owner[a], c.method_owner[b], where + ' owner')
        if ra.struct.ImplFlags != rb.struct.ImplFlags:
            self.issues[key].append('impl flags %#x vs %#x' % (ra.struct.ImplFlags, rb.struct.ImplFlags))
        self.unify(r.sig(ra.Signature.value, 'member'), c.sig(rb.Signature.value, 'member'), key, 'signature')
        pa, pb = r.params[a], c.params[b]
        for seq in sorted(set(pa) | set(pb)):
            fa = r.row('Param', pa[seq]).struct.Flags if seq in pa else 0
            fb = c.row('Param', pb[seq]).struct.Flags if seq in pb else 0
            if fa != fb or r.marshal.get(('Param', pa.get(seq))) != c.marshal.get(('Param', pb.get(seq))):
                self.issues[key].append('parameter %d flags or marshaling differ' % seq)
        if (a in self.vt['r']) != (b in self.vt['c']):
            self.issues[key].append('vtfixup slot on one side only')
        if ra.ImplFlags.miNative or not ra.Rva or not rb.Rva:
            if not (ra.ImplFlags.miNative and rb.ImplFlags.miNative) and bool(ra.Rva) != bool(rb.Rva):
                self.issues[key].append('body on one side only')
            elif str(ra.Name) != str(rb.Name):
                self.issues[key].append('native method %s vs %s' % (ra.Name, rb.Name))
            return
        self.compare_bodies(a, b, key)

    @staticmethod
    def field_size(img, sig):
        t = sig[1]
        while t[0] in (0x1F, 0x20):
            t = t[2]
        if t[0] == 0x11 and t[1][0] == 'def':
            lay = img.layout.get(t[1][2])
            return lay[1] if lay else None
        return {0x04: 1, 0x05: 1, 0x06: 2, 0x07: 2, 0x08: 4, 0x09: 4, 0x0A: 8, 0x0B: 8, 0x0C: 4, 0x0D: 8,
                0x18: 4, 0x19: 4, 0x0F: 4}.get(t[0])

    def line(self, x, side):
        off, name, kind, val, size = x
        if kind == 'tok':
            arg = self.show(val, side)
        elif kind in ('br1', 'br4'):
            arg = 'IL_%04x' % (off + size + val)
        elif kind == 'switch':
            arg = '(%s)' % ', '.join('IL_%04x' % (off + size + t) for t in val)
        else:
            arg = '' if val is None else str(val)
        return ('IL_%04x %-10s %s' % (off, name, arg)).rstrip()

    def ins(self, img, rid):
        return [(off, name, kind, img.token(val) if kind == 'tok' else val, size)
                for off, name, kind, val, size in cil.decode(img.body(rid).code)]

    def is_stub(self, b):
        """A candidate body that calls the marker function (STUB_MARKER, defined by our source) is a stub: it
        exists so that the code around it compiles (a delegate's target, a callee), and is not compared."""
        for off, name, kind, val, size in cil.decode(self.c.body(b).code):
            if name in ('call', 'callvirt') and kind == 'tok':
                t = self.c.token(val)
                if t[0] == 'def' and t[1] == 'MethodDef' and str(self.c.row('MethodDef', t[2]).Name) == STUB_MARKER:
                    return True
        return False

    def renamed_string(self, x, y, b):
        """Whether the candidate's string y is the reference's x with a designer component's old name replaced
        by its new one, as self.renames says for the class of candidate method b: whole (the component's Name)
        or before a dot (its resources' names, "pictureBox1.Image")."""
        if not self.renames or x[0] != 'str' or y[0] != 'str':
            return False
        cls = self.c.name('TypeDef', self.c.method_owner[b]).rsplit('.', 1)[-1]
        mx, my = COMPONENT_STRING.match(x[1]), COMPONENT_STRING.match(y[1])
        return bool(mx and my and mx.group(2) == my.group(2)
                    and self.renames.get(cls, {}).get(mx.group(1)) == my.group(1))

    def compare_bodies(self, a, b, key):
        r, c = self.r, self.c
        if self.is_stub(b):
            self.results.append((a, b, 'STUB', []))
            return
        ba, bb = r.body(a), c.body(b)
        ia, ib = self.ins(r, a), self.ins(c, b)
        aligned = len(ia) == len(ib) and all(
            x[0] == y[0] and x[1] == y[1] and (x[2] not in ('br1', 'br4', 'switch') or x[3] == y[3])
            for x, y in zip(ia, ib))
        detail = []
        n_before = len(self.issues[key])
        if aligned:
            for x, y in zip(ia, ib):
                if x[1] == 'ldstr' and x[3] != y[3] and self.renamed_string(x[3], y[3], b):
                    self.renamed[key].append('IL_%04x ldstr: %r -> %r' % (x[0], x[3][1], y[3][1]))
                    continue
                self.unify(x[3], y[3], key, 'IL_%04x %s' % (x[0], x[1]))
            self.unify(r.token(ba.locsig) if ba.locsig else None, c.token(bb.locsig) if bb.locsig else None,
                       key, 'locals')
        if ba.maxstack != bb.maxstack:
            self.issues[key].append('max stack %d vs %d' % (ba.maxstack, bb.maxstack))
        if ba.init != bb.init:
            self.issues[key].append('init locals %s vs %s' % (ba.init, bb.init))
        if ba.fat != bb.fat:
            self.issues[key].append('header %s vs %s' % ('fat' if ba.fat else 'tiny', 'fat' if bb.fat else 'tiny'))
        if len(ba.eh) != len(bb.eh):
            self.issues[key].append('%d vs %d exception clauses' % (len(ba.eh), len(bb.eh)))
        else:
            for ea, eb in zip(ba.eh, bb.eh):
                if ea[:5] != eb[:5]:
                    self.issues[key].append('exception clause %s vs %s' % (ea[:5], eb[:5]))
                elif ea[0] == 0:
                    self.unify(r.token(ea[5]), c.token(eb[5]), key, 'catch type')
                elif ea[0] & 1 and ea[5] != eb[5]:
                    self.issues[key].append('filter offset %#x vs %#x' % (ea[5], eb[5]))
        if not aligned:
            self.issues[key].append('instructions differ (%d vs %d instructions, %d vs %d bytes)'
                                    % (len(ia), len(ib), len(ba.code), len(bb.code)))
            detail = list(difflib.unified_diff([self.line(x, 'r') for x in ia], [self.line(y, 'c') for y in ib],
                                               'reference', 'candidate', n=2, lineterm=''))
        if len(self.issues[key]) == n_before:
            ra_, rb_ = self.masked(r, ba, ia), self.masked(c, bb, ib)
            raw = ra_[0] == rb_[0]
            status = ('RENAMED' if self.renamed[key] else 'MATCH') if raw else 'same IL, raw bytes differ'
            if not raw:
                self.issues[key].append('raw bytes differ beyond token numbers')
            elif ra_[1] != rb_[1]:
                self.stale_tokens += 1
        else:
            status = 'DIFFERENT'
        self.results.append((a, b, status, detail))

    @staticmethod
    def masked(img, b, ins):
        """The body's bytes with token numbers zeroed (Verifier.masked_raw), and also the class-token field of
        finally/fault clauses, which the CLR ignores and VS2003 fills with a stale TypeRef number from the
        object file; returned separately so a difference there can be counted."""
        raw = bytearray(Verifier.masked_raw(img, b, ins))
        stale = []
        end = (12 if b.fat else 1) + len(b.code)
        more = b.fat and img.rd(b.rva, 1)[0] & 0x8
        while more:
            p = (end + 3) & ~3
            kind = raw[p]
            fat = kind & 0x40
            size = int.from_bytes(raw[p + 1:p + 4], 'little') if fat else raw[p + 1]
            n, w = (size // 24, 24) if fat else (size // 12, 12)
            for k in range(n):
                q = p + 4 + k * w
                flags = int.from_bytes(raw[q:q + (4 if fat else 2)], 'little')
                if flags & 6:  # finally or fault
                    t = q + (20 if fat else 8)
                    stale.append(bytes(raw[t:t + 4]))
                    raw[t:t + 4] = bytes(4)
            end = p + 4 + n * w
            more = kind & 0x80
        return bytes(raw), stale

    def custom_attributes(self):
        def collect(img, side):
            out = collections.defaultdict(collections.Counter)
            for row in img.rows('CustomAttribute'):
                par = img.coded(row.Parent)
                if not par or par[0] != 'def':
                    continue
                t, rid = par[1], par[2]
                if side == 'c':
                    if rid not in self.rev[t]:
                        continue
                    rid = self.rev[t][rid]
                elif rid not in self.pairs[t]:
                    continue
                ctor = self.show(img.coded(row.Type), side)
                out[(t, rid)][(ctor, bytes(row.Value.value) if row.Value else b'')] += 1
            return out
        ca, cb = collect(self.r, 'r'), collect(self.c, 'c')
        self.attributes = sum(sum(v.values()) for v in ca.values())
        for k in set(ca) | set(cb):
            x, y = ca.get(k, collections.Counter()), cb.get(k, collections.Counter())
            for (ctor, val), n in (x - y).items():
                self.issues[k].append('custom attribute only in the reference: %s %s' % (ctor, val.hex()))
            for (ctor, val), n in (y - x).items():
                self.issues[k].append('custom attribute only in the candidate: %s %s' % (ctor, val.hex()))

    def drain(self):
        while self.queue:
            self.compare(*self.queue.popleft())


def names(img):
    out = {}
    for table in DEFS:
        for rid in range(1, len(img.rows(table)) + 1):
            n = img.name(table, rid)
            k, i = n, 1
            while k in out:
                i += 1
                k = '%s#%d' % (n, i)
            out[k] = (table, rid)
    return out


def load_renames(path):
    """{class: {old name: new name}} of the designer components (kind 'control') in tools\\renames.tsv."""
    out = collections.defaultdict(dict)
    for line in open(path, encoding='utf-8-sig'):
        if not line.strip() or line.startswith('#'):
            continue
        f = line.rstrip('\r\n').split('\t')
        if f[0] == 'control':
            out[f[1]][f[2]] = f[3]
    return out


def pair(r, c, pairs_path, renames=None):
    """Pair the candidate's definitions with the reference's from the anchors in pairs_path, compare every
    pair (which grows the pairing), and return the Matcher."""
    m = Matcher(r, c)
    m.renames = renames or {}
    nr, nc = names(r), names(c)
    errors = []
    m.bind('TypeDef', 1, 1, '<Module>')
    for ln, line in enumerate(open(pairs_path, encoding='utf-8-sig'), 1):
        line = line.strip()
        if not line or line.startswith('#'):
            continue
        line = line.split(' #', 1)[0].strip()  # a trailing comment; overloads are name#2, without a space
        cn, rn = [s.strip() for s in line.split('=', 1)]
        if cn not in nc or rn not in nr:
            errors.append('%s:%d: unknown name %s' % (pairs_path, ln, cn if cn not in nc else rn))
            continue
        (tc, ic), (tr, ir) = nc[cn], nr[rn]
        if tc != tr:
            errors.append('%s:%d: %s is a %s, %s a %s' % (pairs_path, ln, cn, tc, rn, tr))
            continue
        m.bind(tr, ir, ic, 'pairs.txt line %d' % ln)
        if tr == 'TypeDef':
            m.anchored_types.append((ir, ic))
            for table, mr, mc in (('MethodDef', r.type_methods, c.type_methods), ('Field', r.type_fields, c.type_fields)):
                byname_c = collections.defaultdict(list)
                for x in mc[ic]:
                    byname_c[str(c.row(table, x).Name)].append(x)
                byname_r = collections.defaultdict(list)
                for x in mr[ir]:
                    byname_r[str(r.row(table, x).Name)].append(x)
                for n, xs in byname_r.items():
                    if len(xs) == len(byname_c.get(n, [])):
                        for x, y in zip(xs, byname_c[n]):
                            m.bind(table, x, y, 'same name in %s' % rn)
    if errors:
        sys.exit('\n'.join(errors))
    m.drain()
    m.custom_attributes()
    return m


def main():
    if len(sys.argv) not in (5, 6):
        sys.exit(__doc__)
    r, c = Image(sys.argv[1], 'r'), Image(sys.argv[2], 'c')
    m = pair(r, c, sys.argv[3], load_renames(sys.argv[5]) if len(sys.argv) == 6 else None)

    out = ['Candidate %s' % sys.argv[2], 'checked against %s' % sys.argv[1], '']
    managed = [x for x in m.results if x[2] != 'STUB']
    stubs = len(m.results) - len(managed)
    match = [x for x in managed if x[2] == 'MATCH']
    renamed = [x for x in managed if x[2] == 'RENAMED']
    il = sum(len(r.body(x[0]).code) for x in match)
    il_renamed = sum(len(r.body(x[0]).code) for x in renamed)
    total = sum(len(r.body(i).code) for i, row in enumerate(r.rows('MethodDef'), 1)
                if row.Rva and not row.ImplFlags.miNative)
    out.append('method bodies compared: %d   MATCH (byte-identical apart from token numbers): %d   RENAMED (the same '
               'but for renamed components\' names): %d   different: %d'
               % (len(managed), len(match), len(renamed), len(managed) - len(match) - len(renamed)))
    # A stub's signature, flags and parameters are compared like any method's: a stub is only replaced by its
    # body later, so they have to be right already.
    bad_stubs = sum(1 for x in m.results if x[2] == 'STUB' and m.issues.get(('MethodDef', x[0])))
    out.append('IL of the MATCH bodies: %d of %d bytes (%.1f%%), with the RENAMED %.1f%%   stubs (written only so the '
               'code compiles, body not compared): %d, of which with a different signature or flags: %d'
               % (il, total, 100.0 * il / total, 100.0 * (il + il_renamed) / total, stubs, bad_stubs))
    if len(sys.argv) == 6:
        out.append('strings of the RENAMED bodies that are renamed components\' names (%s): %d'
                   % (sys.argv[5], sum(len(v) for v in m.renamed.values())))
    natives = [a for a in m.pairs['MethodDef'] if r.row('MethodDef', a).ImplFlags.miNative]
    out.append('native methods paired by name: %d   types paired: %d   fields paired: %d'
               % (len(natives), len(m.pairs['TypeDef']), len(m.pairs['Field'])))
    other = sum(len(v) for k, v in m.issues.items() if not (isinstance(k, tuple) and k[0] == 'MethodDef'))
    out.append('issues outside method bodies: %d' % other)
    out.append('custom attributes on paired definitions compared: %d   pointers in native globals compared by target: %d'
               % (m.attributes, m.pointers))
    out.append('MATCH bodies whose finally/fault clauses carry a different stale class token (ignored by the CLR): %d'
               % m.stale_tokens)
    out.append('')
    out.append('Progress by type (reference bodies; IL in bytes):')
    status = {a: s for a, b, s, d in m.results}
    rows = collections.OrderedDict()
    for i, row in enumerate(r.rows('MethodDef'), 1):
        if not row.Rva or row.ImplFlags.miNative:
            continue
        t = r.name('TypeDef', r.method_owner[i])
        v = rows.setdefault(t, collections.Counter())
        n = len(r.body(i).code)
        s = status.get(i, 'not written')
        v['methods'] += 1
        v['il'] += n
        v[s] += 1
        if s == 'MATCH':
            v['match_il'] += n
    out.append('  %-26s %7s %10s %7s %7s %7s %6s %7s %7s' % ('type', 'bodies', 'IL', 'MATCH', 'IL %', 'RENAMED', 'STUB',
                                                            'DIFFER', 'unwritten'))
    for t, v in sorted(rows.items(), key=lambda kv: -kv[1]['il']):
        out.append('  %-26s %7d %10d %7d %6.1f%% %7d %6d %7d %7d' % (
            t, v['methods'], v['il'], v['MATCH'], 100.0 * v['match_il'] / v['il'], v['RENAMED'], v['STUB'],
            v['DIFFERENT'] + v['same IL, raw bytes differ'], v['not written']))
    out.append('')
    out.append('Method bodies:')
    for a, b, status, detail in sorted(m.results, key=lambda x: r.name('MethodDef', x[0])):
        out.append('  %-10s %-45s = %s' % (status if status in ('MATCH', 'STUB', 'RENAMED') else 'DIFFERENT',
                                          r.name('MethodDef', a), c.name('MethodDef', b)))
        for msg in m.issues.get(('MethodDef', a), []):
            out.append('               ' + msg)
        if m.renamed.get(('MethodDef', a)) and status == 'RENAMED':
            out.append('               %d strings are renamed components\' names:' % len(m.renamed[('MethodDef', a)]))
            out.extend('                 ' + s for s in m.renamed[('MethodDef', a)])
        out.extend('               ' + d for d in detail)
    rest = [(k, v) for k, v in m.issues.items() if v and not (isinstance(k, tuple) and k[0] == 'MethodDef'
                                                             and any(x[0] == k[1] for x in m.results))]
    if rest:
        out.append('')
        out.append('Other differences:')
        for k, v in sorted(rest, key=lambda kv: str(kv[0])):
            label = k if isinstance(k, str) else '%s %s = %s' % (k[0], r.name(k[0], k[1]),
                                                                    c.name(k[0], m.pairs[k[0]][k[1]]) if k[1] in m.pairs[k[0]] else '?')
            for msg in v:
                out.append('  %s: %s' % (label, msg))
    out.append('')
    out.append('Reference members of paired types not written yet:')
    for ir, ic in m.anchored_types:
        if ir == 1:
            # <Module>: its methods with a body (not the CRT and Windows functions it imports); its globals
            # are the native data, which pairs through the code that uses it.
            left = [r.name('MethodDef', x) for x in r.type_methods[ir]
                    if x not in m.pairs['MethodDef'] and r.row('MethodDef', x).Rva
                    and not r.row('MethodDef', x).ImplFlags.miNative]
        else:
            left = [r.name(t, x) for t, mm in (('MethodDef', r.type_methods), ('Field', r.type_fields))
                    for x in mm[ir] if x not in m.pairs[t]]
        out.append('  %s: %s' % (r.name('TypeDef', ir), ', '.join(left) if left else 'none'))
    out.append('')
    out.append('Paired types (reference = candidate):')
    for a, b in sorted(m.pairs['TypeDef'].items()):
        lay = r.layout.get(a)
        out.append('  %-40s = %s%s' % (r.name('TypeDef', a), c.name('TypeDef', b), '  (size %d)' % lay[1] if lay else ''))
    out.append('Paired fields (reference = candidate):')
    for a, b in sorted(m.pairs['Field'].items()):
        out.append('  %-40s = %s' % (r.name('Field', a), c.name('Field', b)))
    with open(sys.argv[4], 'w', encoding='utf-8') as f:
        f.write('\n'.join(out) + '\n')
    print('\n'.join(out[:7]))
    bad = len(managed) - len(match) - len(renamed) + other + bad_stubs
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
