#!/usr/bin/env python3
"""Write one of the reference's classes as MC++ (VS .NET 2003 syntax): its fields, and stubs for its methods.

usage: gen_class.py <reference.exe> <Type> <out.h> [--write m1,m2,...] [--map GStruct11=HWND__,...]
                    [--all [--ic <designer.inc>]]
       gen_class.py <reference.exe> "<Module>" <out.inc> --globals 0-21,31-35 [--write ...] [--map ...]

Without --all, <out.h> gets, for <Type> (e.g. ns0.Form1), the lines to include inside its class body:

* its fields, in metadata order (which is declaration order), with their access, as MC++ declarations;
* a stub for every method of <Type> that the methods named in --write call or take the address of (a
  delegate's target), apart from those methods themselves.

With --all, <out.h> is the whole header of the class, the way the VS .NET 2003 designer lays a form out:
every member in the class body, the methods in metadata order (which is their declaration order). A method
named in --write gets a line `// @write <name>` where its hand-written definition goes; every other method
is a stub. For a form, the constructor and Dispose are the designer's (the constructor only calls
InitializeComponent, Dispose disposes the container field), and InitializeComponent's body is the file given
with --ic (from tools/designer_to_mcpp.py), unless they are named in --write. The fields come after Dispose.

With --globals, <out.inc> gets stubs for the global functions (<Module>::smethod_N) whose numbers are in
the ranges, in order, as free functions; again a `// @write <name>` line for those named in --write.

A stub has the reference's signature and a body that calls PilotStub(), which match_il.py reports as STUB
instead of comparing. The program's own native types have only obfuscated names in the reference
(GStructN); --map gives the C++ name to print for them, and an unmapped one is printed as a name that
doesn't compile.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cil  # noqa: E402
from verify_reference import Image  # noqa: E402

PRIM = {0x01: 'void', 0x02: 'bool', 0x03: '__wchar_t', 0x04: 'signed char', 0x05: 'unsigned char',
        0x06: 'short', 0x07: 'unsigned short', 0x08: 'int', 0x09: 'unsigned int', 0x0A: '__int64',
        0x0B: 'unsigned __int64', 0x0C: 'float', 0x0D: 'double', 0x0E: 'System::String*',
        0x18: 'System::IntPtr', 0x19: 'System::UIntPtr', 0x1C: 'System::Object*'}
ACCESS = {1: 'private', 2: 'private', 3: 'private', 4: 'protected', 5: 'public', 6: 'public'}
# WndProc overrides carry this demand in the reference (a permission set with Unrestricted="true").
FULL_TRUST = ('[System::Security::Permissions::PermissionSet(System::Security::Permissions::SecurityAction::Demand, '
              'Name="FullTrust")]')


class Printer:
    def __init__(self, img, names):
        self.img, self.names = img, names

    def tname(self, t):
        """A TypeDef/TypeRef as a C++ name, without the pointer."""
        if t[0] == 'typeref':
            return '::'.join(x for x in t[2].split('.') + [t[3]] if x)
        if t[0] == 'def':
            row = self.img.row('TypeDef', t[2])
            short = str(row.TypeName)
            if short in self.names:
                return self.names[short]
            if str(row.TypeNamespace) == 'ns0' and not short.startswith(('GStruct', 'Struct')):
                return 'JungleFlasher::' + short
            return 'UNMAPPED_' + short
        return 'UNKNOWN_TYPE'

    def is_value(self, t):
        """Whether a signature element is a value type (a managed struct or enum, or a native struct)."""
        if t[0] == 0x11:
            return True
        return t[0] in (0x1F, 0x20) and self.is_value(t[2])

    def type(self, t):
        e = t[0]
        if e in PRIM:
            return PRIM[e]
        if e in (0x1F, 0x20):  # modopt / modreq
            mod, inner = t[1], t[2]
            name = mod[3] if mod[0] == 'typeref' else ''
            if name == 'IsConstModifier':
                s = self.type(inner)
                return s if s.startswith('const ') else 'const ' + s
            if name in ('IsLong', 'IsLongModifier'):
                return {0x08: 'long', 0x09: 'unsigned long'}.get(inner[0], self.type(inner))
            if name == 'NoSignSpecifiedModifier' and inner[0] == 0x04:
                return 'char'
            if name == 'IsCXXReferenceModifier' and inner[0] == 0x0F:
                return self.type(inner[1]) + '&'
            return self.type(inner)
        if e == 0x0F:
            return self.type(t[1]) + '*'
        if e == 0x10:
            # A managed byref: MC++ writes a pointer (WndProc(Message* m) is WndProc(Message&) in IL).
            return self.type(t[1]) + '*' if self.is_value(t[1]) else self.type(t[1]) + '&'
        if e == 0x11:
            return self.tname(t[1])
        if e == 0x12:
            return self.tname(t[1]) + '*'
        if e == 0x1D:
            return self.type(t[1]) + ' __gc[]'
        return 'UNKNOWN_SIG_%#x' % e

    @staticmethod
    def callconv(t):
        """Splits a return type into its calling convention (CallConvStdcall etc., a modopt the compiler puts
        on a global function's return type) and the type without it."""
        if t[0] in (0x1F, 0x20):
            name = t[1][3] if t[1][0] == 'typeref' else ''
            if name.startswith('CallConv'):
                return name[8:].lower(), Printer.callconv(t[2])[1]
            cc, inner = Printer.callconv(t[2])
            return cc, (t[0], t[1], inner)
        return None, t

    def default(self, t):
        """An expression of the type, for a stub's return statement."""
        if self.is_value(t):
            return '%s()' % self.type(t)
        return '0'


def find_type(img, name):
    return next(i for i in range(1, len(img.rows('TypeDef')) + 1) if img.name('TypeDef', i) == name)


def field_lines(img, p, tid, inline):
    out, access = [], None
    for f in img.type_fields[tid]:
        row = img.row('Field', f)
        acc = ACCESS.get(row.struct.Flags & 7, 'private')
        sig = img.sig(row.Signature.value, 'member')
        static = 'static ' if row.struct.Flags & 0x10 else ''
        if inline:
            out.append('\t%s: %s%s %s;' % (acc, static, p.type(sig[1]), row.Name))
            continue
        if acc != access:
            out.append('%s:' % acc)
            access = acc
        out.append('\t%s%s %s;' % (static, p.type(sig[1]), row.Name))
    return out


def declarator(img, p, m, cls):
    """The method's declaration without its access label: specifiers, return type, name, parameters."""
    row = img.row('MethodDef', m)
    name = str(row.Name)
    sig = img.sig(row.Signature.value, 'member')
    ret, params = sig[3], sig[4]
    pn = img.params[m]
    args = ', '.join('%s %s' % (p.type(t), img.row('Param', pn[i + 1]).Name if i + 1 in pn else 'arg%d' % i)
                     for i, t in enumerate(params))
    static = 'static ' if row.struct.Flags & 0x10 else ''
    cc, ret = p.callconv(ret)
    if cls is None:  # a global function
        conv = ' __stdcall' if cc == 'stdcall' else ''
        return '%s%s %s(%s)' % (p.type(ret), conv, name, args), ret
    if name == '.ctor':
        return '%s(%s)' % (cls, args or 'void'), ret
    if name == '.cctor':
        return 'static %s()' % cls, ret
    if name == 'Finalize':
        return '~%s()' % cls, ret
    return '%s%s %s(%s)' % (static, p.type(ret), name, args), ret


def stub(img, p, m, cls):
    decl, ret = declarator(img, p, m, cls)
    body = 'PilotStub();' if ret[0] == 0x01 else 'PilotStub(); return %s;' % p.default(ret)
    return '%s { %s }' % (decl, body)


def container_field(img, p, tid):
    for f in img.type_fields[tid]:
        row = img.row('Field', f)
        t = p.type(img.sig(row.Signature.value, 'member')[1])
        if t in ('System::ComponentModel::Container*', 'System::ComponentModel::IContainer*'):
            return str(row.Name)
    return None


def whole_class(img, p, tid, written, ic):
    row = img.row('TypeDef', tid)
    cls = str(row.TypeName)
    base = p.tname(img.coded(row.Extends))
    form = base == 'System::Windows::Forms::Form'
    out = ['#pragma once',
           '// JungleFlasher\'s %s (reference: %s), laid out as the VS .NET 2003 designer writes a form: the whole'
           % (cls, img.name('TypeDef', tid)),
           '// class in this header, its methods defined in the class body in the reference\'s method order. '
           'Generated',
           '// by tools/gen_class.py --all; a stub (calls PilotStub()) is replaced by the method when it is written.',
           '',
           '#using <mscorlib.dll>',
           '#using <System.dll>',
           '#using <System.Data.dll>',
           '#using <System.Drawing.dll>',
           '#using <System.Windows.Forms.dll>',
           '#using <System.Xml.dll>',
           '',
           'void PilotStub();',
           '',
           'namespace JungleFlasher',
           '{',
           '\tusing namespace System;',
           '\tusing namespace System::ComponentModel;',
           '\tusing namespace System::Collections;',
           '\tusing namespace System::Windows::Forms;',
           '\tusing namespace System::Data;',
           '\tusing namespace System::Drawing;',
           '',
           '\tpublic __gc class %s : public %s' % (cls, base),
           '\t{']
    container = container_field(img, p, tid) if form else None
    fields_done = False
    for m in img.type_methods[tid]:
        mrow = img.row('MethodDef', m)
        name = str(mrow.Name)
        acc = ACCESS.get(mrow.struct.Flags & 7, 'private')
        if name in written:
            out.append('\t// @write %s' % name)
        elif form and name == '.ctor':
            out += ['\tpublic:', '\t\t%s(void)' % cls, '\t\t{', '\t\t\tInitializeComponent();', '\t\t}']
        elif form and name == 'Dispose' and container:
            out += ['', '\tprotected:', '\t\tvoid Dispose(Boolean disposing)', '\t\t{',
                    '\t\t\tif (disposing && %s)' % container, '\t\t\t{', '\t\t\t\t%s->Dispose();' % container,
                    '\t\t\t}', '\t\t\t__super::Dispose(disposing);', '\t\t}']
        elif form and name == 'InitializeComponent' and ic:
            with open(ic, encoding='cp1252') as fh:
                lines = fh.read().splitlines()
            out += ['', '\tprivate:', '\t\tvoid InitializeComponent(void)', '\t\t{']
            out += [ln for ln in lines if not ln.startswith('// Generated by')]
            out += ['\t\t}', '']
        elif name == 'WndProc':
            out.append('\t%s: %s' % (acc, FULL_TRUST))
            out.append('\t\tvoid WndProc(System::Windows::Forms::Message* m) { PilotStub(); }')
        else:
            out.append('\t%s: %s' % (acc, stub(img, p, m, cls)))
        if not fields_done and (name == 'Dispose' or not form):
            out.append('')
            out += field_lines(img, p, tid, True)
            fields_done = True
    out += ['\t};', '}']
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('reference')
    ap.add_argument('type')
    ap.add_argument('out')
    ap.add_argument('--write', default='')
    ap.add_argument('--map', default='')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--ic')
    ap.add_argument('--globals')
    a = ap.parse_args()
    img = Image(a.reference, 'r')
    names = dict(x.split('=', 1) for x in a.map.split(',') if x)
    p = Printer(img, names)
    tid = find_type(img, a.type)
    written = set(x for x in a.write.split(',') if x)
    methods = {str(img.row('MethodDef', m).Name): m for m in img.type_methods[tid]}
    unknown = written - set(methods)
    if unknown:
        sys.exit('not methods of %s: %s' % (a.type, ', '.join(sorted(unknown))))

    if a.globals:
        want = set()
        for r in a.globals.split(','):
            lo, _, hi = r.partition('-')
            want.update(range(int(lo), int(hi or lo) + 1))
        out = []
        for m in img.type_methods[tid]:
            name = str(img.row('MethodDef', m).Name)
            if not name.startswith('smethod_') or int(name[8:]) not in want:
                continue
            if name in written:
                out.append('// @write %s' % name)
            else:
                decl, ret = declarator(img, p, m, None)
                out += [decl, '{', '\tPilotStub();']
                if ret[0] != 0x01:
                    out.append('\treturn %s;' % p.default(ret))
                out += ['}', '']
        with open(a.out, 'w', newline='\r\n', encoding='cp1252') as fh:
            fh.write('\n'.join(out) + '\n')
        print('%s: %d global functions' % (a.out, len(want)))
        return

    if a.all:
        out = whole_class(img, p, tid, written, a.ic)
        with open(a.out, 'w', newline='\r\n', encoding='cp1252') as fh:
            fh.write('\n'.join(out) + '\n')
        n = len(img.type_methods[tid])
        print('%s: %d fields, %d methods (%d to write by hand)' % (a.out, len(img.type_fields[tid]), n, len(written)))
        return

    out = ['// Generated by tools/gen_class.py from the reference (%s): the declarations of %s\'s members, '
           'for inclusion' % (os.path.basename(a.reference), a.type),
           '// inside its class body. Fields in metadata order; stubs for the methods the hand-written ones '
           'use.', '']
    out += field_lines(img, p, tid, False)
    used = []
    for n in sorted(written, key=lambda n: methods[n]):
        for off, name, kind, val, size in cil.decode(img.body(methods[n]).code):
            if kind == 'tok' and name in ('call', 'callvirt', 'ldftn', 'ldvirtftn', 'newobj'):
                t = img.token(val)
                if t[0] == 'def' and t[1] == 'MethodDef' and img.method_owner.get(t[2]) == tid \
                        and str(img.row('MethodDef', t[2]).Name) not in written and t[2] not in used:
                    used.append(t[2])
    if used:
        out.append('')
        out.append('\t// Stubs: the reference\'s methods the hand-written ones use, not written yet.')
    cls = str(img.row('TypeDef', tid).TypeName)
    for m in sorted(used):
        acc = ACCESS.get(img.row('MethodDef', m).struct.Flags & 7, 'private')
        out.append('%s:' % acc)
        out.append('\t%s' % stub(img, p, m, cls))
    with open(a.out, 'w', newline='\r\n') as fh:
        fh.write('\n'.join(out) + '\n')
    print('%s: %d fields, %d stubs' % (a.out, len(img.type_fields[tid]), len(used)))


if __name__ == '__main__':
    main()
