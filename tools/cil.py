"""Minimal CIL decoder: yields (offset, opcode_name, operand_kind, operand_value, size)."""
import struct

# kinds: None, 'i1','u1','i2','u2','i4','i8','r4','r8','tok','br1','br4','switch'
ONE = {}
def _d(code, name, kind=None): ONE[code] = (name, kind)
for c, n in [(0x00,'nop'),(0x01,'break'),(0x02,'ldarg.0'),(0x03,'ldarg.1'),(0x04,'ldarg.2'),(0x05,'ldarg.3'),
             (0x06,'ldloc.0'),(0x07,'ldloc.1'),(0x08,'ldloc.2'),(0x09,'ldloc.3'),(0x0A,'stloc.0'),(0x0B,'stloc.1'),
             (0x0C,'stloc.2'),(0x0D,'stloc.3'),(0x14,'ldnull'),(0x15,'ldc.i4.m1'),(0x16,'ldc.i4.0'),(0x17,'ldc.i4.1'),
             (0x18,'ldc.i4.2'),(0x19,'ldc.i4.3'),(0x1A,'ldc.i4.4'),(0x1B,'ldc.i4.5'),(0x1C,'ldc.i4.6'),(0x1D,'ldc.i4.7'),
             (0x1E,'ldc.i4.8'),(0x25,'dup'),(0x26,'pop'),(0x2A,'ret')]:
    _d(c, n)
for c, n in [(0x0E,'ldarg.s'),(0x0F,'ldarga.s'),(0x10,'starg.s'),(0x11,'ldloc.s'),(0x12,'ldloca.s'),(0x13,'stloc.s')]:
    _d(c, n, 'u1')
_d(0x1F, 'ldc.i4.s', 'i1'); _d(0x20, 'ldc.i4', 'i4'); _d(0x21, 'ldc.i8', 'i8'); _d(0x22, 'ldc.r4', 'r4'); _d(0x23, 'ldc.r8', 'r8')
_d(0x27, 'jmp', 'tok'); _d(0x28, 'call', 'tok'); _d(0x29, 'calli', 'tok')
for i, n in enumerate(['br','brfalse','brtrue','beq','bge','bgt','ble','blt','bne.un','bge.un','bgt.un','ble.un','blt.un']):
    _d(0x2B + i, n + '.s', 'br1'); _d(0x38 + i, n, 'br4')
_d(0x45, 'switch', 'switch')
for i, n in enumerate(['ldind.i1','ldind.u1','ldind.i2','ldind.u2','ldind.i4','ldind.u4','ldind.i8','ldind.i','ldind.r4',
                       'ldind.r8','ldind.ref','stind.ref','stind.i1','stind.i2','stind.i4','stind.i8','stind.r4','stind.r8',
                       'add','sub','mul','div','div.un','rem','rem.un','and','or','xor','shl','shr','shr.un','neg','not',
                       'conv.i1','conv.i2','conv.i4','conv.i8','conv.r4','conv.r8','conv.u4','conv.u8']):
    _d(0x46 + i, n)
_d(0x6F, 'callvirt', 'tok'); _d(0x70, 'cpobj', 'tok'); _d(0x71, 'ldobj', 'tok'); _d(0x72, 'ldstr', 'tok')
_d(0x73, 'newobj', 'tok'); _d(0x74, 'castclass', 'tok'); _d(0x75, 'isinst', 'tok'); _d(0x76, 'conv.r.un')
_d(0x79, 'unbox', 'tok'); _d(0x7A, 'throw')
for c, n in [(0x7B,'ldfld'),(0x7C,'ldflda'),(0x7D,'stfld'),(0x7E,'ldsfld'),(0x7F,'ldsflda'),(0x80,'stsfld'),(0x81,'stobj')]:
    _d(c, n, 'tok')
for i, n in enumerate(['conv.ovf.i1.un','conv.ovf.i2.un','conv.ovf.i4.un','conv.ovf.i8.un','conv.ovf.u1.un',
                       'conv.ovf.u2.un','conv.ovf.u4.un','conv.ovf.u8.un','conv.ovf.i.un','conv.ovf.u.un']):
    _d(0x82 + i, n)
_d(0x8C, 'box', 'tok'); _d(0x8D, 'newarr', 'tok'); _d(0x8E, 'ldlen'); _d(0x8F, 'ldelema', 'tok')
for i, n in enumerate(['ldelem.i1','ldelem.u1','ldelem.i2','ldelem.u2','ldelem.i4','ldelem.u4','ldelem.i8','ldelem.i',
                       'ldelem.r4','ldelem.r8','ldelem.ref','stelem.i','stelem.i1','stelem.i2','stelem.i4','stelem.i8',
                       'stelem.r4','stelem.r8','stelem.ref']):
    _d(0x90 + i, n)
_d(0xA3, 'ldelem', 'tok'); _d(0xA4, 'stelem', 'tok'); _d(0xA5, 'unbox.any', 'tok')
for i, n in enumerate(['conv.ovf.i1','conv.ovf.u1','conv.ovf.i2','conv.ovf.u2','conv.ovf.i4','conv.ovf.u4',
                       'conv.ovf.i8','conv.ovf.u8']):
    _d(0xB3 + i, n)
_d(0xC2, 'refanyval', 'tok'); _d(0xC3, 'ckfinite'); _d(0xC6, 'mkrefany', 'tok'); _d(0xD0, 'ldtoken', 'tok')
for i, n in enumerate(['conv.u2','conv.u1','conv.i','conv.ovf.i','conv.ovf.u','add.ovf','add.ovf.un','mul.ovf',
                       'mul.ovf.un','sub.ovf','sub.ovf.un','endfinally']):
    _d(0xD1 + i, n)
_d(0xDD, 'leave', 'br4'); _d(0xDE, 'leave.s', 'br1'); _d(0xDF, 'stind.i'); _d(0xE0, 'conv.u')

TWO = {0x00:('arglist',None),0x01:('ceq',None),0x02:('cgt',None),0x03:('cgt.un',None),0x04:('clt',None),
       0x05:('clt.un',None),0x06:('ldftn','tok'),0x07:('ldvirtftn','tok'),0x09:('ldarg','u2'),0x0A:('ldarga','u2'),
       0x0B:('starg','u2'),0x0C:('ldloc','u2'),0x0D:('ldloca','u2'),0x0E:('stloc','u2'),0x0F:('localloc',None),
       0x11:('endfilter',None),0x12:('unaligned.','u1'),0x13:('volatile.',None),0x14:('tail.',None),
       0x15:('initobj','tok'),0x16:('constrained.','tok'),0x17:('cpblk',None),0x18:('initblk',None),
       0x19:('no.','u1'),0x1A:('rethrow',None),0x1C:('sizeof','tok'),0x1D:('refanytype',None),0x1E:('readonly.',None)}

SIZES = {None: 0, 'i1': 1, 'u1': 1, 'br1': 1, 'i2': 2, 'u2': 2, 'i4': 4, 'br4': 4, 'r4': 4, 'tok': 4, 'i8': 8, 'r8': 8}
FMT = {'i1': '<b', 'u1': '<B', 'br1': '<b', 'i2': '<h', 'u2': '<H', 'i4': '<i', 'br4': '<i', 'r4': '<I', 'tok': '<I',
       'i8': '<q', 'r8': '<Q'}


def decode(code):
    """Yield (offset, name, kind, value, size). Raises ValueError on an unknown opcode or truncation."""
    i = 0
    n = len(code)
    while i < n:
        start = i
        op = code[i]; i += 1
        if op == 0xFE:
            if i >= n: raise ValueError('truncated 0xFE at %#x' % start)
            ent = TWO.get(code[i]); i += 1
        else:
            ent = ONE.get(op)
        if ent is None:
            raise ValueError('unknown opcode %#x at %#x' % (op, start))
        name, kind = ent
        if kind == 'switch':
            cnt = struct.unpack_from('<I', code, i)[0]
            targets = list(struct.unpack_from('<%di' % cnt, code, i + 4))
            i += 4 + 4 * cnt
            val = targets
        else:
            sz = SIZES[kind]
            if i + sz > n: raise ValueError('truncated operand at %#x' % start)
            val = struct.unpack_from(FMT[kind], code, i)[0] if sz else None
            i += sz
        yield start, name, kind, val, i - start
