"""Make ildasm's listing of the mixed-mode JungleFlasher 0.1.96 assemble with ilasm.

ilasm can't emit native code, so the 141 native methods (all statically linked CRT or
linker import thunks; none are application code) are replaced:

- import thunks (jmp [IAT])  -> pinvokeimpl("<dll>" as "<name>" <cc>)
- static CRT functions        -> pinvokeimpl("msvcrt.dll" as "<name>" cdecl)
- std::_Lockit (a Monitor), std::_String_base::_Xlen/_Xran (VC7.1 STL, not in msvcrt) -> small IL bodies
- _WinMainCRTStartup (native CRT entry) -> managed entry point that calls WinMain (smethod_89)

Then the absolute pointers in native data that pointed into code that no longer exists:

- FieldRVA function-pointer globals pointing at a linker "jmp [slot]" thunk are moved onto
  the vtfixup slot itself: the CLR writes the unmanaged-callable thunk address there at load.
- globals pointing at the old native std::_Lockit::~_Lockit (used by C++ unwind) are moved onto
  a new vtfixup slot for the IL stub that replaces it.
- data tables made only of pointers to other data labels become &(label) items (ilasm emits
  the relocations).

Usage: rewrite_il.py <deobfuscated exe> <in.il> <out.il> <report.txt>
Exits non-zero if anything is left that the rewrite doesn't understand.
"""
import collections
import re
import struct
import sys

import pefile

exe, src, dst, rep = sys.argv[1:5]
pe = pefile.PE(exe)
base = pe.OPTIONAL_HEADER.ImageBase
il = open(src, encoding='utf-8-sig').read()
report = []
problems = []


def R(*a):
    report.append(' '.join(str(x) for x in a))


def u32(rva):
    return struct.unpack('<I', pe.get_data(rva, 4))[0]


def is_thunk(rva):
    return pe.get_data(rva, 2) == b'\xff\x25'


iat = {}
for imp in pe.DIRECTORY_ENTRY_IMPORT:
    for i in imp.imports:
        iat[i.address - base] = (imp.dll.decode(), (i.name or b'').decode())

# --- 1. native methods ---------------------------------------------------------------------

# smethod_159 is the debug-CRT operator new(size, std::_DebugHeapTag_t const&, char* file, int line).
# It is cdecl, so binding it to malloc(size) is safe: the caller pops the extra arguments.
CRT_ALIAS = {'new': '??2@YAPAXI@Z', 'delete': '??3@YAXPAX@Z', 'smethod_159': 'malloc'}
LOCKIT_DTOR_SLOT = 'D_JF_LOCKIT_DTOR'
vtfixups = re.findall(r'^\.vtfixup .*$', il, re.M)
lockit_vtentry = len(vtfixups) + 1
# VC7.1 std::_Lockit(kind) enters a CRT critical section and ~_Lockit leaves it. JungleFlasher starts
# worker threads, so keep a real (reentrant) lock: one Monitor for all lock kinds, on the Type object of
# the _Lockit struct itself. (A new global field would renumber field tokens, and ildasm prints those
# inside the names of privatescope fields, e.g. ppInt_0$PST0400004D, breaking the IL comparison.)
lm = re.search(r'std\._Lockit\.__ctor\(valuetype ([\w.]+)\*', il)
if not lm:
    sys.exit('std._Lockit.__ctor not found: is this the expected input?')
LOCK_OBJ = ('ldtoken %s\n  call class [mscorlib]System.Type [mscorlib]System.Type::GetTypeFromHandle('
            'valuetype [mscorlib]System.RuntimeTypeHandle)' % lm.group(1))
STUB_BODIES = {
    'std._Lockit.__ctor': '%s\n  call void [mscorlib]System.Threading.Monitor::Enter(object)\n'
                          '  ldarg.0\n  ret' % LOCK_OBJ,
    'std._Lockit.__dtor': '.vtentry %d : 1\n  %s\n'
                          '  call void [mscorlib]System.Threading.Monitor::Exit(object)\n  ret' % (lockit_vtentry, LOCK_OBJ),
    'std._String_base._Xlen': 'ldstr "string too long"\n  newobj instance void [mscorlib]System.Exception::.ctor(string)\n  throw',
    'std._String_base._Xran': 'ldstr "invalid string position"\n  newobj instance void [mscorlib]System.Exception::.ctor(string)\n  throw',
}
NATIVE_STUB_RVAS = {0x173310: ('std._Lockit.__dtor', LOCKIT_DTOR_SLOT)}

m = re.search(r'\.method public static (int32 modopt\(\[mscorlib\]System\.Runtime\.CompilerServices\.CallConvStdcall\)) '
              r'\s*smethod_89\((.*?)\) cil managed', il, re.S)
if not m or '.vtentry 89 : 1' not in il[m.end():m.end() + 200]:
    sys.exit('WinMain (smethod_89, vtentry 89) not found: is this the expected input?')
params = [re.sub(r'\s+[A-Za-z_][A-Za-z_0-9]*$', '', p.strip()) for p in m.group(2).split(',')]
winmain_call = 'call %s smethod_89(%s)' % (m.group(1), ', '.join(params))
# WinMain ignores its arguments, so pass hInstance = hPrev = lpCmdLine = 0, nShowCmd = SW_SHOWDEFAULT.
ENTRY_BODY = ('.entrypoint\n  .maxstack 4\n  ldc.i4.0\n  conv.u\n  ldc.i4.0\n  conv.u\n  ldc.i4.0\n  conv.u\n'
              '  ldc.i4.s 10\n  %s\n  ret' % winmain_call)

pat = re.compile(r'(\.method public (?:specialname )?static )pinvokeimpl\(/\* No map \*/\)(.*?) native unmanaged preservesig'
                 r'\s*\{(.*?)\} // end of global method (\S+)', re.S)
kinds = collections.Counter()


def repl(mo):
    head, sig, body, name = mo.groups()
    rva = int(re.search(r'Managed TargetRVA = 0x([0-9A-Fa-f]+)', body).group(1), 16)
    attrs = '\n'.join(l for l in body.splitlines() if l.strip().startswith('.custom'))
    if name == '_WinMainCRTStartup':
        kinds['entry point'] += 1
        return '%s%s cil managed\n{\n  %s\n} // end of global method %s' % (head, sig, ENTRY_BODY, name)
    if name in STUB_BODIES:
        kinds['IL stub'] += 1
        return '%s%s cil managed\n{\n%s\n  .maxstack 8\n  %s\n} // end of global method %s' % (
            head, sig, attrs, STUB_BODIES[name], name)
    cc = 'cdecl' if ('CallConvCdecl' in sig or ' vararg ' in sig) else 'winapi'
    if is_thunk(rva) and (u32(rva + 2) - base) in iat:
        dll, entry = iat[u32(rva + 2) - base]
        kinds['import thunk'] += 1
    else:
        dll, entry = 'msvcrt.dll', CRT_ALIAS.get(name, name)
        cc = 'cdecl'
        kinds['static CRT -> msvcrt.dll'] += 1
    R('pinvoke %-34s -> %s!%s %s' % (name, dll, entry, cc))
    return '%spinvokeimpl("%s" as "%s" %s)%s cil managed preservesig\n{\n%s\n} // end of global method %s' % (
        head, dll, entry, cc, sig, attrs, name)


il, n = pat.subn(repl, il)
R('native methods rewritten:', n, dict(kinds))
if n != 141 or 'pinvokeimpl(/* No map */)' in il:
    problems.append('expected 141 native methods, rewrote %d' % n)

# new vtfixup slot for the std::_Lockit::~_Lockit stub
last = vtfixups[-1]
il = il.replace(last, last + '\n.vtfixup [1] int32 retainappdomain at %s\n.data %s = int32(0)' % (
    LOCKIT_DTOR_SLOT, LOCKIT_DTOR_SLOT), 1)

# --- 2. pointers in native data --------------------------------------------------------------
labels = {}
for mo in re.finditer(r'^\.data (?:cil )?D_([0-9A-F]{8}) = ', il, re.M):
    labels[int(mo.group(1), 16)] = mo.start()
relocs = sorted(e.rva for blk in pe.DIRECTORY_ENTRY_BASERELOC for e in blk.entries if e.type == 3)
reloc_set = set(relocs)
handled = set()

fieldpat = re.compile(r'^(\.field [^\n]*? at )D_([0-9A-F]{8})$', re.M)
moved = collections.Counter()


def fremap(mo):
    rva = int(mo.group(2), 16)
    if rva not in reloc_set:
        return mo.group(0)
    tgt = u32(rva) - base
    if is_thunk(tgt) and (u32(tgt + 2) - base) in labels:
        slot = u32(tgt + 2) - base
        moved['managed function pointer -> its vtfixup slot'] += 1
        handled.add(rva)
        R('fnptr D_%08X -> vtfixup slot D_%08X' % (rva, slot))
        return '%sD_%08X' % (mo.group(1), slot)
    if tgt in NATIVE_STUB_RVAS:
        name, slot = NATIVE_STUB_RVAS[tgt]
        moved['pointer to native %s -> stub slot' % name] += 1
        handled.add(rva)
        R('fnptr D_%08X -> %s (%s stub)' % (rva, slot, name))
        return '%s%s' % (mo.group(1), slot)
    return mo.group(0)


il = fieldpat.sub(fremap, il)
for k, v in moved.items():
    R('globals moved:', v, k)
# the field rewrite changed text lengths: recompute label offsets
labels = {}
for mo in re.finditer(r'^\.data (?:cil )?D_([0-9A-F]{8}) = ', il, re.M):
    labels[int(mo.group(1), 16)] = mo.start()


def label_text(rva):
    start = labels[rva]
    ends = [x for x in (il.find('\n.', start + 1), il.find('\n\n', start)) if x != -1]
    return il[start:min(ends or [len(il)])]


def label_size(text):
    mo = re.search(r'bytearray \(([^)]*)\)', text, re.S)
    if not mo:
        return None
    return len(re.findall(r'\b[0-9A-F]{2}\b', re.sub(r'//[^\n]*', '', mo.group(1))))


tables = 0
for lab in sorted(labels):
    text = label_text(lab)
    size = label_size(text)
    if not size:
        continue
    inside = [r for r in relocs if lab <= r < lab + size and r not in handled]
    if not inside:
        continue
    words = range(0, size, 4)
    if size % 4 == 0 and all((lab + o) in reloc_set for o in words) and all((u32(lab + o) - base) in labels for o in words):
        items = ', '.join('&(D_%08X)' % (u32(lab + o) - base) for o in words)
        il = il.replace(text, '.data D_%08X = { %s }' % (lab, items))
        tables += 1
        handled.update(lab + o for o in words)
        R('pointer table D_%08X -> %s' % (lab, items))
    else:
        for r in inside:
            problems.append('unhandled pointer at %#x -> %#x' % (r, u32(r) - base))
R('pointer tables relinked:', tables)
R('pointers in managed-visible data left unhandled:', sum(1 for p in problems if p.startswith('unhandled')))

# 32BITREQUIRED; not ILONLY (vtfixups); no strong-name signature (the author's key isn't available)
il = il.replace('.corflags 0x00000008', '.corflags 0x00000002')
open(dst, 'w', encoding='utf-8').write(il)
open(rep, 'w').write('\n'.join(report + ['PROBLEM: ' + p for p in problems]) + '\n')
print('\n'.join(l for l in report if not l.startswith(('pinvoke ', 'fnptr ', 'pointer table '))))
if problems:
    print('\n'.join('PROBLEM: ' + p for p in problems))
    sys.exit(1)
