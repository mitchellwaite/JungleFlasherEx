#!/usr/bin/env python3
"""Check that a deobfuscated build is faithful to the released JungleFlasher.exe.

usage: verify_reference.py <released.exe> <compared.exe> <report.txt> [--pairs <pairs.json>]

<compared.exe> is the de4dot build or the reference tools/jfref makes from the release. --pairs writes
the pairing (release row number -> row number in the compared build, per table) as JSON; tools/jfref
takes the de4dot build's names through it.

The two files can't be compared byte for byte: deobfuscation renumbers metadata tokens, decrypts the
strings and removes the obfuscator's helpers. So every type, method and field of the compared build is
paired with one in the release, and the pairs are compared structurally:

* code: every instruction and operand. Tokens are resolved: strings by content, framework references
  by full name and signature, the program's own types, methods and fields by pairing. A call to one of
  Spices.Net's string decryptors in the release must be an `ldstr` of the decrypted text in the compared
  build; the decryption is done here, independently of de4dot and of tools/jfref.
* method headers (max stack, init locals, locals signature) and exception clauses; for bodies with the
  same IL, also the raw bytes (header, code, padding, exception sections) apart from token numbers;
* signatures, flags, class layouts, nesting, parameter flags and marshaling, FieldRVA addresses,
  vtfixup slots, custom attributes and embedded resources;
* every byte of the image outside the metadata, the IL method bodies and the resources.

Pairs start from anchors (same body RVA, same vtfixup slot, same FieldRVA address, the entry point)
and grow through the references found while comparing. They must stay one-to-one. Exit code 1 if
anything differs that isn't one of the known obfuscator or de4dot artefacts.
"""
import collections
import json
import logging
import os
import struct
import sys

logging.disable(logging.WARNING)
import dnfile  # noqa: E402

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cil  # noqa: E402

TOKEN_TABLES = {0x01: 'TypeRef', 0x02: 'TypeDef', 0x04: 'Field', 0x06: 'MethodDef', 0x0A: 'MemberRef',
                0x11: 'StandAloneSig', 0x1B: 'TypeSpec', 0x1A: 'ModuleRef'}
DEFS = ('TypeDef', 'MethodDef', 'Field')

# Spices.Net's string decryptor and its key setup, as opcode sequences (operands checked separately).
DECRYPTOR_OPS = ['ldsfld', 'ldsfld', 'ldc.i4', 'ldc.i4', 'callvirt', 'ret']
CCTOR_OPS = ['ldc.i4', 'newarr', 'dup', 'ldtoken', 'call', 'call', 'stsfld', 'call', 'stsfld', 'ret']
KEYXOR_OPS = ['call', 'callvirt', 'callvirt', 'stloc.0', 'ldloc.0', 'ldlen', 'conv.i4', 'conv.u1', 'stloc.1',
              'ldc.i4.0', 'stloc.2', 'br.s', 'ldarg.0', 'ldloc.2', 'ldarg.0', 'ldloc.2', 'ldelem.u1', 'ldloc.0',
              'ldloc.1', 'not', 'ldloc.2', 'conv.u1', 'and', 'conv.u1', 'ldelem.u1', 'xor', 'conv.u1', 'stelem.i1',
              'ldloc.2', 'ldc.i4.1', 'add', 'stloc.2', 'ldloc.2', 'ldarg.0', 'ldlen', 'conv.i4', 'blt.s',
              'ldarg.0', 'ret']


class Body:
    def __init__(self, img, rva):
        h = img.rd(rva, 12)
        self.rva = rva
        self.eh = []
        self.tok_pos = []  # offsets (from rva) of 4-byte tokens outside the code: locals signature, catch types
        if h[0] & 3 == 2:
            self.fat, self.maxstack, self.init, self.locsig = False, 8, False, 0
            self.code = img.rd(rva + 1, h[0] >> 2)
            self.end = rva + 1 + len(self.code)
            return
        flags = struct.unpack('<H', h[:2])[0]
        hs = (flags >> 12) * 4
        self.fat = True
        self.maxstack, cs, self.locsig = struct.unpack('<HII', h[2:12])
        self.init = bool(flags & 0x10)
        self.tok_pos.append(8)
        self.code = img.rd(rva + hs, cs)
        end = rva + hs + cs
        more = flags & 0x8
        while more:
            # Clause count as the CLR computes it (corhlpr.h EHCount): DataSize / clause size. VS2003 writes
            # DataSize without the 4-byte section header (24 for one fat clause), so don't subtract it.
            p = (end + 3) & ~3
            kind = img.rd(p, 1)[0]
            if kind & 0x40:
                size = int.from_bytes(img.rd(p + 1, 3), 'little')
                n = size // 24
                raw = img.rd(p + 4, n * 24)
                for k in range(n):
                    self.eh.append(struct.unpack_from('<6I', raw, k * 24))
                    if self.eh[-1][0] == 0:
                        self.tok_pos.append(p + 4 + k * 24 + 20 - rva)
                end = p + 4 + n * 24
            else:
                size = img.rd(p + 1, 1)[0]
                n = size // 12
                raw = img.rd(p + 4, n * 12)
                for k in range(n):
                    fl, to, tl, ho, hl, tok = struct.unpack_from('<HHBHBI', raw, k * 12)
                    self.eh.append((fl, to, tl, ho, hl, tok))
                    if fl == 0:
                        self.tok_pos.append(p + 4 + k * 12 + 8 - rva)
                end = p + 4 + n * 12
            more = kind & 0x80
        self.end = end


class Image:
    def __init__(self, path, side):
        self.path, self.side = path, side
        self.dn = dnfile.dnPE(path)
        self.md = self.dn.net.mdtables
        self.data = self.dn.__data__
        self.t = {t.name: t for t in self.md.tables_list}
        self.cache = {}
        ptr = self.t.get('MethodPtr')
        self.method_owner, self.field_owner = {}, {}
        self.type_methods, self.type_fields = collections.defaultdict(list), collections.defaultdict(list)
        for i, t in enumerate(self.rows('TypeDef'), 1):
            for x in t.MethodList or []:
                r = x.row_index
                if x.table is not None and x.table.name == 'MethodPtr':
                    r = ptr.rows[r - 1].Method.row_index
                self.method_owner[r] = i
                self.type_methods[i].append(r)
            for x in t.FieldList or []:
                self.field_owner[x.row_index] = i
                self.type_fields[i].append(x.row_index)
        self.params = collections.defaultdict(dict)  # method rid -> sequence -> param rid
        for i, m in enumerate(self.rows('MethodDef'), 1):
            for x in m.ParamList or []:
                p = self.row('Param', x.row_index)
                self.params[i][p.Sequence] = x.row_index
        self.marshal = {}
        for r in self.rows('FieldMarshal'):
            self.marshal[(r.Parent.table.name, r.Parent.row_index)] = bytes(r.NativeType.value)
        self.fieldrva = {r.Field.row_index: r.Rva for r in self.rows('FieldRva')}
        self.layout = {r.Parent.row_index: (r.PackingSize, r.ClassSize) for r in self.rows('ClassLayout')}
        self.enclosing = {r.NestedClass.row_index: r.EnclosingClass.row_index for r in self.rows('NestedClass')}

    def rows(self, name):
        t = self.t.get(name)
        return t.rows if t else []

    def row(self, name, rid):
        return self.t[name].rows[rid - 1]

    def sec(self, rva):
        for s in self.dn.sections:
            if s.VirtualAddress <= rva < s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData):
                return s
        return None

    def rd(self, rva, n):
        s = self.sec(rva)
        off = rva - s.VirtualAddress + s.PointerToRawData
        return self.data[off:off + n]

    def body(self, rid):
        key = ('body', rid)
        if key not in self.cache:
            self.cache[key] = Body(self, self.row('MethodDef', rid).Rva)
        return self.cache[key]

    def us(self, off):
        v = self.dn.net.user_strings.get(off)
        return getattr(v, 'value', v)

    def name(self, table, rid):
        r = self.row(table, rid)
        if table == 'TypeDef':
            return ('%s.%s' % (r.TypeNamespace, r.TypeName)).lstrip('.')
        owner = (self.method_owner if table == 'MethodDef' else self.field_owner).get(rid)
        return '%s::%s' % (self.name('TypeDef', owner) if owner else '?', r.Name)

    # ---- canonical forms: nested tuples; the program's own definitions appear as ('def', table, rid)
    def typeref(self, rid):
        r = self.row('TypeRef', rid)
        sc = r.ResolutionScope
        if sc.table is None:
            scope = None
        elif sc.table.name == 'TypeRef':
            scope = self.typeref(sc.row_index)
        elif sc.table.name == 'AssemblyRef':
            scope = ('asm', str(self.row('AssemblyRef', sc.row_index).Name))
        elif sc.table.name == 'ModuleRef':
            scope = ('modref', str(self.row('ModuleRef', sc.row_index).Name))
        else:
            scope = (sc.table.name,)
        return ('typeref', scope, str(r.TypeNamespace), str(r.TypeName))

    def tdr(self, coded):
        tag, rid = coded & 3, coded >> 2
        if tag == 0:
            return ('def', 'TypeDef', rid)
        if tag == 1:
            return self.typeref(rid)
        return ('typespec', self.sig(self.row('TypeSpec', rid).Signature.value, 'type'))

    def coded(self, ci):
        if ci is None or ci.table is None or not ci.row_index:
            return None
        n, rid = ci.table.name, ci.row_index
        if n in DEFS:
            return ('def', n, rid)
        if n == 'TypeRef':
            return self.typeref(rid)
        if n == 'TypeSpec':
            return ('typespec', self.sig(self.row('TypeSpec', rid).Signature.value, 'type'))
        if n == 'MemberRef':
            return self.memberref(rid)
        if n == 'ModuleRef':
            return ('modref', str(self.row('ModuleRef', rid).Name))
        return (n, rid)

    def memberref(self, rid):
        r = self.row('MemberRef', rid)
        sig = bytes(r.Signature.value)
        cs = self.sig(sig, 'member')
        par = r.Class
        if par.table.name == 'TypeDef':
            tname = str(r.Name)
            for kind, rids in (('MethodDef', self.type_methods[par.row_index]),
                               ('Field', self.type_fields[par.row_index])):
                for x in rids:
                    m = self.row(kind, x)
                    if str(m.Name) == tname and bytes(m.Signature.value) == sig:
                        return ('def', kind, x)
            return ('memberref-unresolved', ('def', 'TypeDef', par.row_index), cs)
        if par.table.name == 'MethodDef':
            return ('vararg', ('def', 'MethodDef', par.row_index), cs)
        return ('memberref', self.coded(par), str(r.Name), cs)

    def token(self, tok):
        t, rid = tok >> 24, tok & 0xFFFFFF
        if t == 0x70:
            return ('str', self.us(rid))
        n = TOKEN_TABLES.get(t)
        if n in DEFS:
            return ('def', n, rid)
        if n == 'TypeRef':
            return self.typeref(rid)
        if n == 'TypeSpec':
            return ('typespec', self.sig(self.row('TypeSpec', rid).Signature.value, 'type'))
        if n == 'MemberRef':
            return self.memberref(rid)
        if n == 'StandAloneSig':
            return ('sig', self.sig(self.row('StandAloneSig', rid).Signature.value, 'member'))
        if n == 'ModuleRef':
            return ('modref', str(self.row('ModuleRef', rid).Name))
        return ('token?', tok)

    def sig(self, blob, mode):
        blob = bytes(blob)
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

        def typ():
            e = blob[pos[0]]
            pos[0] += 1
            if e in (0x0F, 0x10, 0x1D, 0x45):  # ptr, byref, szarray, pinned
                return (e, typ())
            if e in (0x11, 0x12):  # valuetype, class
                return (e, self.tdr(u()))
            if e in (0x1F, 0x20):  # cmod reqd/opt
                return (e, self.tdr(u()), typ())
            if e == 0x41:  # sentinel
                return (e, typ())
            if e == 0x14:  # array
                t = typ()
                rank = u()
                sizes = tuple(u() for _ in range(u()))
                los = tuple(u() for _ in range(u()))
                return (e, t, rank, sizes, los)
            if e in (0x13, 0x1E):
                return (e, u())
            if e == 0x1B:
                return (e, method())
            if e == 0x15:
                t = typ()
                return (e, t, tuple(typ() for _ in range(u())))
            return (e,)

        def method():
            cc = blob[pos[0]]
            pos[0] += 1
            gen = u() if cc & 0x10 else 0
            n = u()
            ret = typ()
            return ('m', cc, gen, ret, tuple(typ() for _ in range(n)))

        if mode == 'type':
            out = typ()
        else:
            cc = blob[0]
            if cc & 0x0F == 0x06:  # field
                pos[0] = 1
                out = ('f', typ())
            elif cc & 0x0F == 0x07:  # locals
                pos[0] = 1
                out = ('l', tuple(typ() for _ in range(u())))
            elif cc & 0x0F == 0x08:  # property
                pos[0] = 1
                n = u()
                out = ('p', typ(), tuple(typ() for _ in range(n)))
            else:
                out = method()
        if pos[0] != len(blob):
            out = ('trailing', out, blob[pos[0]:].hex())
        return out


class Verifier:
    def __init__(self, o, d):
        self.o, self.d = o, d
        self.pairs = {t: {} for t in DEFS}
        self.rev = {t: {} for t in DEFS}
        self.queue = collections.deque()
        self.issues = []
        self.notes = collections.Counter()
        self.decryptors = {}  # orig method rid -> string
        self.helper_methods = set()
        self.resmgr_ctors = {}
        self.proxies = {}      # release method -> the obfuscator's copy of its body
        self.dead_loads = []   # rewritten bodies whose only lost references are loads (dead stores removed)
        self.rewritten = []    # (release rid, de4dot rid, where): instruction streams differ
        self.header_only = []  # same instructions, different method header
        self.raw_differs = []  # same IL and header, but the bytes differ beyond token numbers (e.g. EH encoding)
        self.op_delta = collections.Counter()

    def issue(self, msg):
        self.issues.append(msg)

    def bind(self, table, a, b, where):
        pm, rm = self.pairs[table], self.rev[table]
        if a in pm or b in rm:
            if pm.get(a) == b:
                return True
            self.issue('%s: conflicting pairing %s o#%d (%s) <-> d#%d (%s); already o#%s <-> d#%s'
                       % (where, table, a, self.o.name(table, a), b, self.d.name(table, b), rm.get(b), pm.get(a)))
            return False
        pm[a], rm[b] = b, a
        self.queue.append((table, a, b))
        return True

    def unify(self, x, y, where):
        if isinstance(x, tuple) and isinstance(y, tuple):
            if len(x) == 3 and len(y) == 3 and x[0] == 'def' and y[0] == 'def':
                if x[1] != y[1]:
                    self.issue('%s: %s vs %s' % (where, x, y))
                    return False
                return self.bind(x[1], x[2], y[2], where)
            if len(x) != len(y):
                self.issue('%s: %r vs %r' % (where, x, y))
                return False
            return all([self.unify(a, b, where) for a, b in zip(x, y)])
        if x != y:
            self.issue('%s: %r vs %r' % (where, x, y))
            return False
        return True

    # ---- Spices.Net string encryption
    def find_decryptors(self):
        o = self.o
        cands = collections.defaultdict(list)
        for rid, m in enumerate(o.rows('MethodDef'), 1):
            if not m.Rva or m.ImplFlags.miNative:
                continue
            b = o.body(rid)
            if len(b.code) != 26:
                continue
            ins = list(cil.decode(b.code))
            if [i[1] for i in ins] != DECRYPTOR_OPS:
                continue
            gs = o.token(ins[4][3])
            if gs[:3] != ('memberref', ('typeref', ('asm', 'mscorlib'), 'System.Text', 'Encoding'), 'GetString'):
                continue
            cands[(ins[0][3], ins[1][3])].append((rid, ins[2][3], ins[3][3]))
        if not cands:
            return
        (enc_tok, arr_tok), lst = max(cands.items(), key=lambda kv: len(kv[1]))
        arr_field = arr_tok & 0xFFFFFF
        # The class constructor that fills the array: ldc.i4 N; newarr byte; ldtoken data; InitializeArray;
        # call keyxor; stsfld array; Encoding.Unicode; stsfld encoding.
        owner = o.field_owner[arr_field]
        cctor = [x for x in o.type_methods[owner] if str(o.row('MethodDef', x).Name) == '.cctor']
        if len(cctor) != 1:
            self.issue('string encryption: no class constructor in %s' % o.name('TypeDef', owner))
            return
        ins = list(cil.decode(o.body(cctor[0]).code))
        if [i[1] for i in ins] != CCTOR_OPS or ins[6][3] != arr_tok or ins[8][3] != enc_tok:
            self.issue('string encryption: unexpected class constructor %s' % [i[1] for i in ins])
            return
        size, data_field, keyxor = ins[0][3], ins[3][3] & 0xFFFFFF, ins[5][3] & 0xFFFFFF
        kins = list(cil.decode(o.body(keyxor).code))
        names = [o.token(i[3])[2] for i in kins[:3]]
        if [i[1] for i in kins] != KEYXOR_OPS or names != ['GetExecutingAssembly', 'GetName', 'GetPublicKey']:
            self.issue('string encryption: unexpected key routine %s' % [i[1] for i in kins])
            return
        data = bytearray(o.rd(o.fieldrva[data_field], size))
        key = bytes(o.row('Assembly', 1).PublicKey.value)
        nk = len(key) & 0xFF
        for i in range(len(data)):
            data[i] ^= key[(~nk & i) & 0xFF]
        for rid, off, n in lst:
            self.decryptors[rid] = bytes(data[off:off + n]).decode('utf-16-le')
        self.helper_methods.update([cctor[0], keyxor])
        self.notes['string decryptor methods'] = len(lst)
        self.notes['encrypted string bytes'] = size

    # ---- comparisons
    def compare(self, table, a, b):
        o, d = self.o, self.d
        ra, rb = o.row(table, a), d.row(table, b)
        where = '%s o#%d %s / d#%d %s' % (table, a, o.name(table, a), b, d.name(table, b))
        if ra.struct.Flags != rb.struct.Flags:
            self.issue('%s: flags %#x vs %#x' % (where, ra.struct.Flags, rb.struct.Flags))
        if table == 'TypeDef':
            self.unify(o.coded(ra.Extends), d.coded(rb.Extends), where + ' extends')
            if o.layout.get(a) != d.layout.get(b):
                self.issue('%s: class layout %s vs %s' % (where, o.layout.get(a), d.layout.get(b)))
            ea, eb = o.enclosing.get(a), d.enclosing.get(b)
            if (ea is None) != (eb is None):
                self.issue('%s: nesting differs' % where)
            elif ea:
                self.bind('TypeDef', ea, eb, where + ' enclosing')
            return
        if table == 'Field':
            self.bind('TypeDef', o.field_owner[a], d.field_owner[b], where + ' owner')
            self.unify(o.sig(ra.Signature.value, 'member'), d.sig(rb.Signature.value, 'member'), where + ' sig')
            if o.fieldrva.get(a) != d.fieldrva.get(b):
                ra_ = o.fieldrva.get(a)
                if ra_ is not None and o.sec(ra_) is None and d.fieldrva.get(b) is None:
                    # One of the deliberately corrupt rows (RVA outside the image) on a decoy type.
                    self.notes['corrupt FieldRVA rows dropped (decoy)'] += 1
                else:
                    self.issue('%s: FieldRVA %s vs %s' % (where, o.fieldrva.get(a), d.fieldrva.get(b)))
            if o.marshal.get(('Field', a)) != d.marshal.get(('Field', b)):
                self.issue('%s: marshaling differs' % where)
            return
        # MethodDef
        self.bind('TypeDef', o.method_owner[a], d.method_owner[b], where + ' owner')
        if ra.struct.ImplFlags != rb.struct.ImplFlags:
            self.issue('%s: impl flags %#x vs %#x' % (where, ra.struct.ImplFlags, rb.struct.ImplFlags))
        self.unify(o.sig(ra.Signature.value, 'member'), d.sig(rb.Signature.value, 'member'), where + ' sig')
        pa, pb = o.params[a], d.params[b]
        for seq in sorted(set(pa) | set(pb)):
            fa = o.row('Param', pa[seq]).struct.Flags if seq in pa else 0
            fb = d.row('Param', pb[seq]).struct.Flags if seq in pb else 0
            ma = o.marshal.get(('Param', pa.get(seq)))
            mb = d.marshal.get(('Param', pb.get(seq)))
            if fa != fb or ma != mb:
                self.issue('%s: parameter %d flags %#x/%#x marshal %s/%s' % (where, seq, fa, fb, ma, mb))
        native = ra.ImplFlags.miNative
        if native or not ra.Rva or not rb.Rva:
            if ra.Rva != rb.Rva and (native or not ra.Rva or not rb.Rva):
                self.issue('%s: RVA %#x vs %#x' % (where, ra.Rva, rb.Rva))
            if native:
                self.notes['native methods paired (same RVA)'] += 1
            return
        self.compare_bodies(a, b, where)

    def release_ins(self, rid):
        """The release's instructions, with the obfuscator undone: a call to a string decryptor becomes the
        ldstr it stands for, and `new` of the resource-name scrambler becomes `new ResourceManager(Type)`."""
        out = []
        for off, name, kind, val, size in cil.decode(self.o.body(rid).code):
            if name == 'call' and (val >> 24) == 0x06 and (val & 0xFFFFFF) in self.decryptors:
                out.append((off, 'ldstr', 'tok', ('str', self.decryptors[val & 0xFFFFFF]), size))
            elif name == 'newobj' and (val >> 24) == 0x06 and (val & 0xFFFFFF) in self.resmgr_ctors:
                out.append((off, name, kind, self.resmgr_ctors[val & 0xFFFFFF], size))
                self.notes['resource-name scrambler constructions undone'] += 1
            else:
                out.append((off, name, kind, self.o.token(val) if kind == 'tok' else val, size))
        return out

    # ---- Spices.Net method proxies and resource-name scrambling
    def in_odata(self, rva):
        return any(s.VirtualAddress <= rva < s.VirtualAddress + s.Misc_VirtualSize
                   for s in self.o.dn.sections if s.Name.startswith(b'.odata'))

    def proxy_target(self, rid):
        """If the release method only forwards its arguments to a method in the obfuscator's section
        (Spices.Net moved the body there), return that method."""
        ins = list(cil.decode(self.o.body(rid).code))
        if len(ins) < 2 or ins[-1][1] != 'ret' or ins[-2][1] != 'call':
            return None
        if not all(x[1].startswith('ldarg') for x in ins[:-2]):
            return None
        tok = ins[-2][3]
        if tok >> 24 != 0x06:
            return None
        target = tok & 0xFFFFFF
        m = self.o.row('MethodDef', target)
        if not m.Rva or m.ImplFlags.miNative or not self.in_odata(m.Rva) or target in self.decryptors:
            return None
        return target

    def find_resmgr(self):
        """Spices.Net renames each form's .resources to a hash and constructs a ResourceManager subclass
        that hashes the name it looks up. de4dot renamed the resources back and constructs the plain
        ResourceManager. Map the subclass constructor to that, and check every renamed resource against
        the hash."""
        o, d = self.o, self.d
        rm = ('typeref', ('asm', 'mscorlib'), 'System.Resources', 'ResourceManager')
        self.resmgr_ctors = {}
        for t, row in enumerate(o.rows('TypeDef'), 1):
            if o.coded(row.Extends) != rm:
                continue
            for x in o.type_methods[t]:
                m = o.row('MethodDef', x)
                if str(m.Name) == '.ctor':
                    self.resmgr_ctors[x] = ('memberref', rm, '.ctor', o.sig(m.Signature.value, 'member'))
                self.helper_methods.add(x)

    def check_resource_names(self):
        """Spices.Net's name hash: rotate right by one after xor-ing in each UTF-16 code unit."""
        o, d = self.o, self.d

        def h(s):
            v = 0
            for c in s:
                v ^= ord(c)
                v = (v >> 1) | ((v & 1) << 31)
            return str(v)

        by_hash = collections.defaultdict(list)  # the hash is weak: short names collide
        for t, row in enumerate(o.rows('TypeDef'), 1):
            by_hash['%s.%s' % (row.TypeNamespace, h(str(row.TypeName) + '.resources'))].append(t)
        names_o = [str(r.Name) for r in o.rows('ManifestResource')]
        names_d = [str(r.Name) for r in d.rows('ManifestResource')]
        ok = 0
        for no, nd in zip(names_o, names_d):
            if no == nd:
                continue
            cands = [t for t in by_hash.get(no, [])
                     if t in self.pairs['TypeDef'] and d.name('TypeDef', self.pairs['TypeDef'][t]) + '.resources' == nd]
            if len(cands) != 1:
                self.issue('resource %s renamed to %s: no paired type whose name hashes to it (candidates %s)'
                           % (no, nd, [o.name('TypeDef', t) for t in by_hash.get(no, [])]))
            else:
                ok += 1
        self.notes['renamed resources matching the hash of their form\'s type'] = ok

    def de4dot_ins(self, rid):
        return [(off, name, kind, self.d.token(val) if kind == 'tok' else val, size)
                for off, name, kind, val, size in cil.decode(self.d.body(rid).code)]

    def compare_bodies(self, a, b, where):
        """Same instructions at the same offsets: unify the operands (this grows the pairing). Otherwise
        de4dot rewrote the body; that is classified after the pairing is complete (restructured())."""
        o, d = self.o, self.d
        p = self.proxy_target(a)
        if p is not None:
            # Compare de4dot's body with the one Spices.Net moved out; de4dot inlined it back.
            self.proxies[a] = p
            self.helper_methods.add(p)
            self.notes['bodies moved out by the obfuscator (proxy) and put back'] += 1
            where += ' [body of proxy target o#%d]' % p
            a = p
        ba, bb = o.body(a), d.body(b)
        ia, ib = self.release_ins(a), self.de4dot_ins(b)
        aligned = len(ia) == len(ib) and all(
            x[0] == y[0] and x[1] == y[1] and (x[2] not in ('br1', 'br4', 'switch') or x[3] == y[3])
            for x, y in zip(ia, ib))
        if not aligned:
            self.rewritten.append((a, b, where))
            return
        for x, y in zip(ia, ib):
            self.unify(x[3], y[3], '%s IL_%04x %s' % (where, x[0], x[1]))
        self.unify(o.token(ba.locsig) if ba.locsig else None, d.token(bb.locsig) if bb.locsig else None,
                   where + ' locals')
        self.compare_eh(ba, bb, where)
        header = []
        if ba.maxstack != bb.maxstack:
            header.append('maxstack %d -> %d' % (ba.maxstack, bb.maxstack))
        if ba.init != bb.init:
            header.append('init locals %s -> %s' % (ba.init, bb.init))
            if any(x[1] == 'localloc' for x in ia):
                self.issue('%s: init locals changed in a method that uses localloc' % where)
        if header:
            self.header_only.append((a, b, where, header))
        else:
            self.notes['bodies: same IL as the release (tokens resolved, strings decrypted)'] += 1
            if self.masked_raw(o, ba, ia) == self.masked_raw(d, bb, ib):
                self.notes['  ... of which byte-identical apart from token numbers (header, code, EH sections)'] += 1
            else:
                self.raw_differs.append(where)
            if ba.code == bb.code and ba.locsig == bb.locsig:
                self.notes['  ... of which fully byte-identical code'] += 1

    @staticmethod
    def masked_raw(img, b, ins):
        """The body's bytes (header, code, padding, exception sections) with every token number zeroed, and
        the release's decryptor calls written as the `ldstr` they stand for."""
        raw = bytearray(img.rd(b.rva, b.end - b.rva))
        hs = 12 if b.fat else 1
        for p in b.tok_pos:
            raw[p:p + 4] = bytes(4)
        for off, name, kind, val, size in ins:
            if kind == 'tok':
                p = hs + off + size - 4
                raw[p:p + 4] = bytes(4)
                if name == 'ldstr':
                    raw[hs + off] = 0x72
        return bytes(raw)

    def compare_eh(self, ba, bb, where):
        if len(ba.eh) != len(bb.eh):
            self.issue('%s: %d vs %d exception clauses' % (where, len(ba.eh), len(bb.eh)))
            return
        for ea, eb in zip(ba.eh, bb.eh):
            if ea[:5] != eb[:5]:
                self.issue('%s: exception clause %s vs %s' % (where, ea[:5], eb[:5]))
            elif ea[0] & 1:
                if ea[5] != eb[5]:
                    self.issue('%s: filter offset %#x vs %#x' % (where, ea[5], eb[5]))
            elif ea[0] == 0:
                self.unify(self.o.token(ea[5]), self.d.token(eb[5]), where + ' catch type')

    def render(self, c, side):
        """A canonical form with the release's definitions replaced by their de4dot partners."""
        if isinstance(c, tuple):
            if len(c) == 3 and c[0] == 'def':
                if side == 'o':
                    p = self.pairs[c[1]].get(c[2])
                    return ('def', c[1], p if p is not None else 'unpaired-o#%d' % c[2])
                return c
            return tuple(self.render(x, side) for x in c)
        return c

    def restructured(self):
        """For bodies de4dot rewrote: compare what they reference (calls, fields, types, strings), as a
        multiset, and summarize how the code changed."""
        out = []
        for a, b, where in self.rewritten:
            ia, ib = self.release_ins(a), self.de4dot_ins(b)
            ra = collections.Counter((x[1], repr(self.render(x[3], 'o'))) for x in ia if x[2] == 'tok')
            rb = collections.Counter((y[1], repr(self.render(y[3], 'd'))) for y in ib if y[2] == 'tok')
            ops_a = collections.Counter(x[1] for x in ia)
            ops_b = collections.Counter(y[1] for y in ib)
            delta = (ops_a - ops_b) + collections.Counter({'+' + k: n for k, n in (ops_b - ops_a).items()})
            ba, bb = self.o.body(a), self.d.body(b)
            nl_a = len(self.o.token(ba.locsig)[1][1]) if ba.locsig else 0
            nl_b = len(self.d.token(bb.locsig)[1][1]) if bb.locsig else 0
            same_refs = ra == rb
            if ba.init != bb.init and any(x[1] == 'localloc' for x in ia):
                self.issue('%s: init locals changed in a method that uses localloc' % where)
            if len(ba.eh) != len(bb.eh):
                self.issue('%s: %d vs %d exception clauses' % (where, len(ba.eh), len(bb.eh)))
            lost, gained = ra - rb, rb - ra
            pure_loads = {'ldstr', 'ldsflda', 'ldflda', 'ldnull', 'ldtoken', 'ldftn'}
            if same_refs:
                kind = 'bodies rewritten by de4dot (same references)'
            elif not gained and all(op in pure_loads for op, _ in lost):
                # e.g. `ldstr ""; stloc.0` into a local nothing reads: de4dot drops the store and the local.
                kind = 'bodies rewritten by de4dot (only loads removed; dead stores, review)'
                self.dead_loads.append((where, dict(lost)))
            else:
                kind = 'bodies rewritten by de4dot (DIFFERENT references)'
                self.issue('%s: rewritten body references differ: release only %s; de4dot only %s'
                           % (where, dict(lost), dict(gained)))
            self.notes[kind] += 1
            for k in delta:
                self.op_delta[k] += delta[k]
            out.append((a, b, where, len(ia), len(ib), nl_a, nl_b, same_refs))
        return out

    def drain(self):
        while self.queue:
            self.compare(*self.queue.popleft())

    def anchors(self):
        o, d = self.o, self.d
        self.bind('TypeDef', 1, 1, '<Module>')
        ep_o = o.dn.net.struct.EntryPointTokenOrRva
        ep_d = d.dn.net.struct.EntryPointTokenOrRva
        self.bind('MethodDef', ep_o & 0xFFFFFF, ep_d & 0xFFFFFF, 'entry point')
        # vtfixup slots: same table, same slots (their bytes are compared with the sections)
        vt_o, vt_d = self.vtfixup_tokens(o), self.vtfixup_tokens(d)
        if len(vt_o) != len(vt_d):
            self.issue('vtfixups: %d vs %d slots' % (len(vt_o), len(vt_d)))
        for (sa, ta), (sb, tb) in zip(vt_o, vt_d):
            if sa != sb:
                self.issue('vtfixup slot address %#x vs %#x' % (sa, sb))
            self.bind('MethodDef', ta & 0xFFFFFF, tb & 0xFFFFFF, 'vtfixup slot %#x' % sa)
        self.notes['vtfixup slots'] = len(vt_o)
        by_rva = collections.defaultdict(list)
        odata = [(s.VirtualAddress, s.VirtualAddress + s.Misc_VirtualSize) for s in o.dn.sections
                 if s.Name.startswith(b'.odata')]
        for rid, m in enumerate(o.rows('MethodDef'), 1):
            # Not in the obfuscator's section: de4dot reused one of its bodies there for a type of its own.
            if m.Rva and not any(lo <= m.Rva < hi for lo, hi in odata):
                by_rva[m.Rva].append(rid)
        for rid, m in enumerate(d.rows('MethodDef'), 1):
            if m.Rva and len(by_rva.get(m.Rva, [])) == 1:
                self.bind('MethodDef', by_rva[m.Rva][0], rid, 'same RVA %#x' % m.Rva)
        fo = collections.defaultdict(list)
        for f, rva in o.fieldrva.items():
            fo[rva].append(f)
        for f, rva in d.fieldrva.items():
            if len(fo.get(rva, [])) == 1:
                self.bind('Field', fo[rva][0], f, 'same FieldRVA %#x' % rva)

    @staticmethod
    def vtfixup_tokens(img):
        c = img.dn.net.struct
        raw = img.rd(c.VTableFixupsRva, c.VTableFixupsSize)
        out = []
        for k in range(0, len(raw) - 7, 8):
            rva, cnt, typ = struct.unpack_from('<IHH', raw, k)
            width = 8 if typ & 2 else 4
            for j in range(cnt):
                out.append((rva + j * width, struct.unpack('<I', img.rd(rva + j * width, 4))[0]))
        return out

    def positional(self):
        """Pair the members left over in already paired types, in declaration order, when the counts agree."""
        o, d = self.o, self.d
        changed = False
        for ta, tb in list(self.pairs['TypeDef'].items()):
            for table, mo, md in (('MethodDef', o.type_methods, d.type_methods), ('Field', o.type_fields, d.type_fields)):
                la = [x for x in mo[ta] if x not in self.pairs[table] and not (
                    table == 'MethodDef' and (x in self.decryptors or x in self.helper_methods
                                              or self.in_odata(o.row(table, x).Rva)))]
                lb = [x for x in md[tb] if x not in self.rev[table]]
                if la and len(la) == len(lb):
                    for x, y in zip(la, lb):
                        self.bind(table, x, y, 'declaration order in %s' % o.name('TypeDef', ta))
                    self.notes['%s paired by declaration order' % table] += len(la)
                    changed = True
        if not changed:
            # Definitions no compared code reaches (unreferenced types, fields used only by bodies de4dot
            # rewrote): de4dot kept the row numbers of everything it didn't delete, so pair equal row numbers
            # when both are free and the flags agree. Each pair is then checked like any other.
            for table in DEFS:
                n = 0
                for r in range(2, min(len(o.rows(table)), len(d.rows(table))) + 1):
                    if r in self.pairs[table] or r in self.rev[table]:
                        continue
                    if table == 'MethodDef' and (r in self.decryptors or r in self.helper_methods
                                                 or self.in_odata(o.row(table, r).Rva)):
                        continue
                    if o.row(table, r).struct.Flags != d.row(table, r).struct.Flags:
                        continue
                    if table == 'TypeDef' and o.layout.get(r) != d.layout.get(r):
                        continue
                    self.bind(table, r, r, 'same row number')
                    n += 1
                if n:
                    self.notes['%s paired by row number (not reached from compared code)' % table] += n
                    changed = True
        return changed

    def custom_attributes(self):
        o, d = self.o, self.d

        render = self.render

        def collect(img, side):
            out = collections.defaultdict(collections.Counter)
            for r in img.rows('CustomAttribute'):
                par = img.coded(r.Parent)
                if par is None:
                    continue
                if par[0] == 'def':
                    key = render(par, side)
                elif r.Parent.table.name in ('Assembly', 'Module'):
                    key = (r.Parent.table.name,)
                else:
                    key = render(par, side)
                ctor = render(img.coded(r.Type), side)
                out[key][(repr(ctor), bytes(r.Value.value) if r.Value else b'')] += 1
            return out

        ca, cb = collect(o, 'o'), collect(d, 'd')
        removed, added = [], []
        for key in set(ca) | set(cb):
            x, y = ca.get(key, collections.Counter()), cb.get(key, collections.Counter())
            for k, n in (x - y).items():
                removed.append((key, k, n))
            for k, n in (y - x).items():
                added.append((key, k, n))
        return removed, added

    def resources(self):
        o, d = self.o, self.d
        out = []

        def blobs(img):
            c = img.dn.net.struct
            res = []
            for r in img.rows('ManifestResource'):
                if r.Implementation and r.Implementation.table is not None and r.Implementation.row_index:
                    res.append((str(r.Name), None))
                    continue
                n = struct.unpack('<I', img.rd(c.ResourcesRva + r.Offset, 4))[0]
                res.append((str(r.Name), bytes(img.rd(c.ResourcesRva + r.Offset + 4, n))))
            return res

        ra, rb = blobs(o), blobs(d)
        if len(ra) != len(rb):
            self.issue('resources: %d vs %d' % (len(ra), len(rb)))
        for (na, xa), (nb, xb) in zip(ra, rb):
            same = xa == xb
            out.append('  %-12s %-40s -> %-40s %d bytes' % ('identical' if same else 'DIFFERENT', na, nb, len(xa or b'')))
            if not same:
                self.issue('resource %s / %s: content differs' % (na, nb))
        return out

    def sections(self):
        """Byte-compare the images outside the metadata, IL bodies, resources and signature."""
        o, d = self.o, self.d
        explained = []
        for img in (o, d):
            c = img.dn.net.struct
            dd = img.dn.OPTIONAL_HEADER.DATA_DIRECTORY
            explained.append((c.MetaDataRva, c.MetaDataRva + c.MetaDataSize, 'metadata'))
            explained.append((c.StrongNameSignatureRva, c.StrongNameSignatureRva + c.StrongNameSignatureSize,
                              'strong-name signature'))
            explained.append((dd[14].VirtualAddress, dd[14].VirtualAddress + dd[14].Size, 'CLR header'))
            explained.append((c.ResourcesRva, c.ResourcesRva + c.ResourcesSize, 'resources (compared above)'))
            for rid, m in enumerate(img.rows('MethodDef'), 1):
                if m.Rva and not m.ImplFlags.miNative:
                    b = img.body(rid)
                    explained.append((b.rva, b.end, 'IL method bodies'))
        explained.sort()
        lines, unexplained = [], 0
        why = collections.Counter()
        for s in d.dn.sections:
            name = s.Name.rstrip(b'\0').decode()
            so = o.sec(s.VirtualAddress)
            if so is None or so.VirtualAddress != s.VirtualAddress:
                lines.append('  %-7s %#08x: only in the compared build (%d bytes; its moved method bodies)'
                             % (name, s.VirtualAddress, s.SizeOfRawData))
                continue
            a = o.data[so.PointerToRawData:so.PointerToRawData + so.SizeOfRawData]
            b = d.data[s.PointerToRawData:s.PointerToRawData + s.SizeOfRawData]
            if len(a) != len(b):
                self.issue('section %s: raw size %d vs %d' % (name, len(a), len(b)))
            diff = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
            un = []
            k = 0
            for i in diff:
                rva = s.VirtualAddress + i
                hit = None
                for lo, hi, w in explained:
                    if lo <= rva < hi:
                        hit = w
                        break
                if hit:
                    why[hit] += 1
                else:
                    un.append(rva)
            unexplained += len(un)
            lines.append('  %-7s %#08x: %7d bytes differ, %d outside the explained ranges'
                         % (name, s.VirtualAddress, len(diff), len(un)))
            if un:
                self.issue('section %s: %d unexplained differing bytes, first at %s'
                           % (name, len(un), ', '.join('%#x' % x for x in un[:8])))
        lines.append('  differing bytes by explanation: ' + ', '.join('%s %d' % kv for kv in why.most_common()))
        # PE headers
        hdr = []
        for f in ('NumberOfSections',):
            va, vb = getattr(o.dn.FILE_HEADER, f), getattr(d.dn.FILE_HEADER, f)
            if va != vb:
                hdr.append('%s %s -> %s' % (f, va, vb))
        for f in ('SizeOfImage', 'SizeOfCode', 'CheckSum', 'AddressOfEntryPoint', 'ImageBase', 'Subsystem',
                  'SizeOfStackReserve', 'SizeOfHeapReserve', 'DllCharacteristics'):
            va, vb = getattr(o.dn.OPTIONAL_HEADER, f), getattr(d.dn.OPTIONAL_HEADER, f)
            if va != vb:
                hdr.append('%s %#x -> %#x' % (f, va, vb))
        for i, (x, y) in enumerate(zip(o.dn.OPTIONAL_HEADER.DATA_DIRECTORY, d.dn.OPTIONAL_HEADER.DATA_DIRECTORY)):
            if (x.VirtualAddress, x.Size) != (y.VirtualAddress, y.Size):
                hdr.append('data directory %d %#x+%#x -> %#x+%#x' % (i, x.VirtualAddress, x.Size, y.VirtualAddress, y.Size))
        c, e = o.dn.net.struct, d.dn.net.struct
        for f in ('Flags', 'EntryPointTokenOrRva', 'MetaDataSize', 'ResourcesSize'):
            if getattr(c, f) != getattr(e, f):
                hdr.append('CLR %s %#x -> %#x' % (f, getattr(c, f), getattr(e, f)))
        if getattr(o.dn.FILE_HEADER, 'Characteristics') != getattr(d.dn.FILE_HEADER, 'Characteristics'):
            hdr.append('Characteristics differ')
        return lines, hdr


def describe_unpaired(img, table, rids, v):
    out = []
    for r in sorted(rids):
        extra = ''
        if table == 'MethodDef':
            m = img.row('MethodDef', r)
            extra = ' (%s, %s)' % ('native' if m.ImplFlags.miNative else 'IL' if m.Rva else 'no body',
                                   ('RVA %#x' % m.Rva) if m.Rva else '')
        out.append('    %s #%d %s%s' % (table, r, img.name(table, r), extra))
    return out


def main():
    args = sys.argv[1:]
    pairs_out = None
    if len(args) == 5 and args[3] == '--pairs':
        pairs_out = args[4]
        args = args[:3]
    if len(args) != 3:
        sys.exit(__doc__)
    sys.argv[1:] = args
    o, d = Image(sys.argv[1], 'o'), Image(sys.argv[2], 'd')
    v = Verifier(o, d)
    v.find_decryptors()
    v.find_resmgr()
    v.anchors()
    v.drain()
    while v.positional():
        v.drain()
    rewritten = v.restructured()
    v.check_resource_names()
    ra, rb = v.custom_attributes()
    res_lines = v.resources()
    sec_lines, hdr = v.sections()

    L = ['Released exe:   %s' % o.path, 'Compared build: %s' % d.path, '']
    n_same = v.notes['bodies: same IL as the release (tokens resolved, strings decrypted)']
    n_rw = len(rewritten)
    L.append('Summary: of %d IL method bodies, %d have the same IL as the release (once the obfuscation is '
             'undone; %d of them byte for byte apart from token numbers), %d have the same instructions under a '
             'different method header, and %d were rewritten (as de4dot\'s control-flow cleanup does; %d of them '
             'with exactly the same calls, fields, types and strings). The compared build is %s the release\'s '
             'compiled IL. Unexplained differences: %d.'
             % (n_same + len(v.header_only) + n_rw, n_same, n_same - len(v.raw_differs), len(v.header_only), n_rw,
                v.notes['bodies rewritten by de4dot (same references)'],
                'NOT' if (n_rw or v.header_only) else 'identical to', len(v.issues)))
    L.append('')
    L.append('Pairing (release <-> compared build):')
    for t in DEFS:
        n_o, n_d = len(o.rows(t)), len(d.rows(t))
        L.append('  %-9s %5d paired; release %5d rows, compared build %5d rows' % (t, len(v.pairs[t]), n_o, n_d))
    L.append('')
    L.append('Counts:')
    for k, n in v.notes.items():
        L.append('  %-70s %d' % (k, n))
    L.append('  %-70s %d' % ('bodies: same IL, method header changed (listed below)', len(v.header_only)))
    L.append('')
    hdr_kinds = collections.Counter('; '.join(h) for _, _, _, h in v.header_only)
    L.append('Header-only changes (same instructions), by kind:')
    for k, n in hdr_kinds.most_common():
        L.append('  %4d  %s' % (n, k))
    L.append('')
    L.append('Same IL and header, but bytes differ beyond token numbers (e.g. exception-section encoding): %d'
             % len(v.raw_differs))
    for where in v.raw_differs[:50]:
        L.append('  ' + where)
    L.append('')
    L.append('Bodies rewritten (instruction streams differ; de4dot\'s control-flow cleanup): %d' % len(rewritten))
    L.append('  instructions removed (-) and added (+) across all of them: ' +
             ', '.join('%s %d' % kv for kv in v.op_delta.most_common()))
    L.append('  release instr -> compared instr, release locals -> compared locals, references:')
    dead = {w for w, _ in v.dead_loads}
    for a, b, where, na, nb, la, lb, same in rewritten:
        L.append('    %5d -> %5d instr  %3d -> %3d locals  %-10s %s'
                 % (na, nb, la, lb, 'same' if same else 'dead-loads' if where in dead else 'DIFFERENT', where))
    L.append('')
    L.append('Rewritten bodies whose only lost references are loads (dead stores de4dot removed; check by hand):')
    for where, lost in v.dead_loads:
        L.append('  %s: %s' % (where, lost))
    L.append('')
    L.append('Release methods whose body the obfuscator had moved into its own section (proxies): %d'
             % len(v.proxies))
    for a, p in sorted(v.proxies.items()):
        L.append('  o#%d %s -> o#%d %s' % (a, o.name('MethodDef', a), p, o.name('MethodDef', p)))
    L.append('')
    L.append('Only in the release (the obfuscator\'s additions, removed in the compared build):')
    L.append('  %d string decryptor methods' % len([r for r in v.decryptors if r not in v.pairs['MethodDef']]))
    L.append('  %d proxy targets (listed above)' % len(set(v.proxies.values())))
    for t in DEFS:
        rest = [r for r in range(1, len(o.rows(t)) + 1) if r not in v.pairs[t]]
        if t == 'MethodDef':
            rest = [r for r in rest if r not in v.decryptors and r not in v.proxies.values()]
        L.append('  %d other %s rows:' % (len(rest), t))
        L += describe_unpaired(o, t, rest, v)
    L.append('')
    L.append('Only in the compared build (its additions):')
    for t in DEFS:
        rest = [r for r in range(1, len(d.rows(t)) + 1) if r not in v.rev[t]]
        L.append('  %d %s rows:' % (len(rest), t))
        L += describe_unpaired(d, t, rest, v)
    L.append('')
    L.append('Custom attributes only in the release (%d):' % len(ra))
    for key, (ctor, val), n in ra:
        L.append('  on %s: %s %s x%d' % (key, ctor[:120], val.hex()[:40], n))
    L.append('Custom attributes only in the compared build (%d):' % len(rb))
    for key, (ctor, val), n in rb:
        L.append('  on %s: %s %s x%d' % (key, ctor[:120], val.hex()[:40], n))
    L.append('')
    L.append('Embedded resources (release name -> compared build\'s name):')
    L += res_lines
    L.append('')
    L.append('Image bytes (same RVA in both files):')
    L += sec_lines
    L.append('PE/CLR header fields that differ: ' + ('; '.join(hdr) if hdr else 'none'))
    L.append('')
    L.append('Issues: %d' % len(v.issues))
    L += ['  ' + x for x in v.issues[:300]]
    if len(v.issues) > 300:
        L.append('  ... %d more' % (len(v.issues) - 300))
    text = '\n'.join(L) + '\n'
    with open(sys.argv[3], 'w', encoding='utf-8') as f:
        f.write(text)
    if pairs_out:
        # The pairing (release row -> second file's row), for tools/jfref to take names from.
        with open(pairs_out, 'w', encoding='utf-8') as f:
            json.dump({t: sorted([a, b] for a, b in v.pairs[t].items()) for t in DEFS}, f)
    print(text if len(text) < 20000 else text[:20000] + '\n[truncated; see report]')
    sys.exit(1 if v.issues else 0)


if __name__ == '__main__':
    main()
