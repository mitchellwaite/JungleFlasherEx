"""IDAPython (IDA 9.x, headless): map the native CRT startup of JungleFlasher.exe to managed code.

The CLR entry point token of JungleFlasher.exe is a *native* method, _WinMainCRTStartup (VS .NET
2003 CRT). This script creates functions at that entry and at the C/C++ initializer-table
entries, and resolves every call into a linker "jmp [slot]" thunk to the vtfixup slot and the
metadata token stored there. That is how WinMain = token 0x0600005A (smethod_89 after de4dot)
was found, and how the three C++ initializers were shown to be CRT-only (checkclr.c,
__security_init_cookie, STL lock init), i.e. there are no managed static initializers to keep.

Load the file with the PE loader, not the .NET loader:
  idat.exe -A -T"Portable executable" -S"ida_crt_startup.py out.txt" -L"ida.log" JungleFlasher.exe
"""
import ida_auto
import ida_bytes
import ida_funcs
import idautils
import idc

CRT_ENTRY = 0x559FD0            # _WinMainCRTStartup (from the MethodDef's RVA, + image base 0x400000)
XC_TABLE = (0x660000, 0x660010)  # __xc_a .. __xc_z (C++ initializers), found in _cinit at 0x55B710
XI_TABLE = (0x660014, 0x66002C)  # __xi_a .. __xi_z (C initializers)

ida_auto.auto_wait()
out = open(idc.ARGV[1], 'w')


def thunk(ea):
    b = ida_bytes.get_bytes(ea, 6)
    if b and b[:2] == b'\xff\x25':
        slot = int.from_bytes(b[2:6], 'little')
        return 'jmp [%#x] -> metadata token %#x' % (slot, ida_bytes.get_dword(slot))
    return None


def dump(ea, maxn=400):
    if not ida_funcs.get_func(ea):
        ida_funcs.add_func(ea)
        ida_auto.auto_wait()
    f = ida_funcs.get_func(ea)
    if not f:
        out.write('no function at %#x\n' % ea)
        return []
    out.write('\n==== %s %#x..%#x\n' % (ida_funcs.get_func_name(f.start_ea), f.start_ea, f.end_ea))
    calls = []
    for i, h in enumerate(idautils.Heads(f.start_ea, f.end_ea)):
        line = idc.generate_disasm_line(h, 0)
        note = ''
        if idc.print_insn_mnem(h) == 'call' and idc.get_operand_type(h, 0) in (idc.o_near, idc.o_far):
            tgt = idc.get_operand_value(h, 0)
            calls.append(tgt)
            note = thunk(tgt) or ''
        if i < maxn:
            out.write('%08x  %s%s\n' % (h, line, ('   ; ' + note) if note else ''))
    return calls


for c in dump(CRT_ENTRY):
    if thunk(c):
        out.write('\nCRT entry calls managed code: %#x %s\n' % (c, thunk(c)))
for lo, hi in (XC_TABLE, XI_TABLE):
    for p in range(lo, hi, 4):
        fn = ida_bytes.get_dword(p)
        if fn:
            out.write('\ninitializer table %#x -> %#x %s\n' % (p, fn, thunk(fn) or '(native)'))
            if not thunk(fn):
                dump(fn, 60)
out.close()
idc.qexit(0)
