#!/usr/bin/env python3
"""Turn a form's InitializeComponent, as ILSpy decompiles it to C#, back into the MC++ the VS .NET 2003
designer wrote.

usage: designer_to_mcpp.py <Form.cs> <FormClass> <out.inc>

<Form.cs> is the file decompile.ps1 writes (work\\cs\\ns0\\<Form>.cs). <out.inc> gets the body of
InitializeComponent as MC++ statements, for inclusion inside the method. The translation undoes what
ILSpy does to designer code and writes it the way the designer did:

* the value-type temporaries ILSpy shows (`Size size = default; size = new Size(..); x.Size = size;`, the
  copies of a Color) are inlined: `this->x->Size = System::Drawing::Size(..);`;
* array initializers become the designer's `__mcTemp__N` arrays filled element by element;
* `this.`/`base.` member access becomes `this->`, static and enum names `::`, strings `S"..."`, floats `F`;
* delegates `new EventHandler(button1_Click)` become `new System::EventHandler(this, button1_Click)`;
* ILSpy's upcasts (`((Control)x).Location`) are dropped and its downcasts become `__try_cast<T*>`.

Statements it doesn't recognize are written as `#error` lines with the C#, so the build stops there.
"""
import re
import sys

VALUE_TYPES = {'System.Drawing.Size', 'System.Drawing.Point', 'System.Drawing.Color', 'System.Drawing.SizeF',
               'System.Drawing.PointF', 'System.Drawing.Rectangle', 'System.Decimal'}
NAMESPACE_ROOTS = ('System', 'AxSHDocVw', 'ns0', 'SHDocVw')

TOKEN = re.compile(r'''\s*(?:
    (?P<str>"(?:[^"\\]|\\.)*")
  | (?P<num>\d+(?:\.\d+)?[fFmMuUlL]?)
  | (?P<id>[A-Za-z_][A-Za-z_0-9]*)
  | (?P<op>\+=|-=|==|!=|&&|\|\||[()\[\]{},;.=|&!+\-*<>?:~])
)''', re.X)


def tokenize(s):
    out, pos = [], 0
    while pos < len(s):
        m = TOKEN.match(s, pos)
        if not m or m.end() == pos:
            if s[pos:].strip() == '':
                break
            raise ValueError('cannot tokenize at %r' % s[pos:pos + 20])
        kind = m.lastgroup
        out.append((kind, m.group(kind)))
        pos = m.end()
    return out


class Parser:
    def __init__(self, toks):
        self.t, self.i = toks, 0

    def peek(self, k=0):
        return self.t[self.i + k] if self.i + k < len(self.t) else (None, None)

    def take(self, val=None):
        tok = self.peek()
        if val is not None and tok[1] != val:
            raise ValueError('expected %r, got %r' % (val, tok[1]))
        self.i += 1
        return tok

    def dotted(self):
        parts = [self.take()[1]]
        while self.peek()[1] == '.' and self.peek(1)[0] == 'id':
            self.take('.')
            parts.append(self.take()[1])
        return parts

    def is_cast(self):
        # (Type)expr or ((Type)expr): a parenthesized dotted name followed by something that starts an operand
        if self.peek()[1] != '(' or self.peek(1)[0] != 'id':
            return False
        j = self.i + 1
        while j < len(self.t) and (self.t[j][0] == 'id' or self.t[j][1] == '.'):
            j += 1
        if j >= len(self.t) or self.t[j][1] != ')':
            return False
        name = ''.join(x[1] for x in self.t[self.i + 1:j])
        if not (name.startswith(NAMESPACE_ROOTS) or name in ('object', 'byte', 'int', 'short', 'float')):
            return False
        nxt = self.t[j + 1] if j + 1 < len(self.t) else (None, None)
        return nxt[0] in ('id', 'str', 'num') or nxt[1] in ('(', '-')

    def expr(self):
        left = self.unary()
        while self.peek()[1] in ('|', '&', '+'):
            op = self.take()[1]
            left = ('bin', op, left, self.unary())
        return left

    def unary(self):
        if self.peek()[1] == '-':
            self.take()
            return ('neg', self.unary())
        if self.is_cast():
            self.take('(')
            typ = '.'.join(self.dotted())
            self.take(')')
            return ('cast', typ, self.unary())
        return self.postfix(self.primary())

    def primary(self):
        kind, val = self.peek()
        if kind == 'str':
            self.take()
            return ('str', val)
        if kind == 'num':
            self.take()
            return ('num', val)
        if val == '(':
            self.take()
            e = self.expr()
            self.take(')')
            return ('paren', e)
        if val == 'new':
            self.take()
            typ = '.'.join(self.dotted())
            if self.peek()[1] == '[':
                self.take('[')
                size = self.expr()
                self.take(']')
                items = []
                if self.peek()[1] == '{':
                    self.take('{')
                    while self.peek()[1] != '}':
                        items.append(self.expr())
                        if self.peek()[1] == ',':
                            self.take(',')
                    self.take('}')
                return ('newarr', typ, size, items)
            return ('new', typ, self.args())
        if val == 'typeof':
            self.take()
            self.take('(')
            typ = '.'.join(self.dotted())
            self.take(')')
            return ('typeof', typ)
        if val in ('true', 'false', 'null'):
            self.take()
            return ('kw', val)
        if kind == 'id':
            return ('name', self.dotted())
        raise ValueError('unexpected %r' % (val,))

    def args(self):
        self.take('(')
        out = []
        while self.peek()[1] != ')':
            out.append(self.expr())
            if self.peek()[1] == ',':
                self.take(',')
        self.take(')')
        return out

    def postfix(self, e):
        while True:
            v = self.peek()[1]
            if v == '(':
                e = ('call', e, self.args())
            elif v == '.':
                self.take('.')
                e = ('member', e, self.take()[1])
            elif v == '[':
                self.take('[')
                idx = self.expr()
                self.take(']')
                e = ('index', e, idx)
            else:
                return e


class Converter:
    def __init__(self, form):
        self.form = form
        self.temps = {}        # local name -> expression (value-type temporaries)
        self.arrays = {}       # local name -> __mcTemp__N
        self.ntemp = 0
        self.out = []

    def ctype(self, typ, pointer=True):
        if '.' not in typ and (typ.startswith('DWebBrowserEvents2_') or typ in ('AxWebBrowser',)):
            typ = 'AxSHDocVw.' + typ  # ILSpy names these through `using AxSHDocVw;`
        parts = typ.split('.')
        if parts[0] == 'ns0':
            parts[0] = 'JungleFlasher'
        if typ == 'object':
            return 'System::Object*'
        name = '::'.join(parts)
        if pointer and typ not in VALUE_TYPES:
            name += '*'
        return name

    def strip_upcast(self, e):
        while e[0] in ('cast', 'paren'):
            e = e[2] if e[0] == 'cast' else e[1]
        return e

    def name(self, parts):
        head = parts[0]
        if head in ('this', 'base'):
            return 'this' + ''.join('->' + p for p in parts[1:])
        if head == 'resourceManager':
            return 'resources' + ''.join('->' + p for p in parts[1:])
        if head in self.temps:
            if len(parts) > 1:
                raise ValueError('member of a temporary: %s' % '.'.join(parts))
            return self.temps.pop(head)
        if head in self.arrays:
            return self.arrays[head] + ''.join('->' + p for p in parts[1:])
        if head in NAMESPACE_ROOTS:
            return '::'.join(['JungleFlasher' if p == 'ns0' else p for p in parts])
        raise ValueError('unknown name %s' % '.'.join(parts))

    def e(self, x, receiver=False):
        k = x[0]
        if k == 'str':
            return 'S' + x[1]
        if k == 'num':
            v = x[1]
            if v[-1] in 'fF':
                return v[:-1] + ('' if '.' in v else '.0') + 'F'
            return v
        if k == 'kw':
            return {'null': '0'}.get(x[1], x[1])
        if k == 'neg':
            return '-' + self.e(x[1])
        if k == 'paren':
            return '(' + self.e(x[1], receiver) + ')'
        if k == 'name':
            return self.name(x[1])
        if k == 'typeof':
            return '__typeof(%s)' % self.ctype(x[1], pointer=False)
        if k == 'bin':
            return '%s %s %s' % (self.e(x[2]), x[1], self.e(x[3]))
        if k == 'cast':
            inner = self.strip_upcast(x[2])
            if receiver or x[1] in ('object', 'System.Windows.Forms.Control', 'System.Windows.Forms.Label',
                                    'System.Windows.Forms.AxHost'):
                return self.e(inner, receiver)
            if x[1] in ('byte', 'int', 'short', 'float'):
                return '(%s)%s' % ({'byte': 'System::Byte'}.get(x[1], x[1]), self.e(inner))
            return '__try_cast<%s>(%s)' % (self.ctype(x[1]), self.e(inner))
        if k == 'member':
            obj = x[1]
            if obj[0] == 'paren' and obj[1][0] == 'cast':
                cast = obj[1]
                if cast[1] == 'System.ComponentModel.ISupportInitialize':
                    return '(__try_cast<%s>(%s))->%s' % (self.ctype(cast[1]), self.e(self.strip_upcast(cast[2])), x[2])
                return '%s->%s' % (self.e(self.strip_upcast(cast[2])), x[2])
            return '%s->%s' % (self.e(obj, True), x[2])
        if k == 'call':
            target = x[1]
            if target[0] == 'member' and target[1][0] == 'paren':
                t = self.e(target)
            else:
                t = self.e(target)
            return '%s(%s)' % (t, ', '.join(self.e(a) for a in x[2]))
        if k == 'new':
            typ = x[1]
            if typ in VALUE_TYPES:
                return '%s(%s)' % (self.ctype(typ, False), ', '.join(self.e(a) for a in x[2]))
            if len(x[2]) == 1 and x[2][0][0] == 'name' and len(x[2][0][1]) == 1 and typ.endswith('Handler'):
                # unqualified, as the designer writes it: it reads &Form::h as 'Form.h', an invalid identifier
                return 'new %s(this, %s)' % (self.ctype(typ, False), x[2][0][1][0])
            return 'new %s(%s)' % (self.ctype(typ, False), ', '.join(self.e(a) for a in x[2]))
        raise ValueError('cannot print %r' % (k,))

    def statement(self, s):
        toks = tokenize(s)
        p = Parser(toks)
        # declarations: `T name = null;` / `T name = default(T);` / `T[] name = null;` / `T name = expr;`
        m = re.match(r'^([A-Za-z_][\w.]*)(\[\])? ([A-Za-z_]\w*) = (.*);$', s)
        if m and not s.startswith(('this.', 'base.')):
            typ, arr, var, rhs = m.groups()
            if rhs == 'null' or rhs.startswith('default('):
                return
            if typ in VALUE_TYPES:
                self.temps[var] = self.e(Parser(tokenize(rhs)).expr())
                return
            raise ValueError('declaration %s' % s)
        lhs_toks = []
        depth = 0
        for j, (kind, val) in enumerate(toks):
            if val in '([{':
                depth += 1
            elif val in ')]}':
                depth -= 1
            elif depth == 0 and val in ('=', '+='):
                left = Parser(toks[:j]).expr()
                right_p = Parser(toks[j + 1:-1])
                right = right_p.expr()
                if right_p.i != len(right_p.t):
                    raise ValueError('trailing tokens')
                return self.assign(left, val, right)
        e = p.expr()
        p.take(';')
        self.out.append('%s;' % self.e(e))

    def assign(self, left, op, right):
        if left[0] == 'name' and len(left[1]) == 1 and left[1][0] not in ('this', 'base'):
            var = left[1][0]
            if var == 'resourceManager':
                self.out.append('System::Resources::ResourceManager *  resources = %s;' % self.e(right))
                return
            if right[0] == 'new' and right[1] in VALUE_TYPES or right[0] == 'name':
                self.temps[var] = self.e(right)
                return
            if right[0] == 'newarr':
                self.ntemp += 1
                t = '__mcTemp__%d' % self.ntemp
                self.arrays[var] = t
                el = self.ctype(right[1])
                self.out.append('%s %s[] = new %s[%s];' % (el, t, el, self.e(right[2])))
                for i, item in enumerate(right[3]):
                    self.out.append('%s[%d] = %s;' % (t, i, self.e(item)))
                return
            raise ValueError('assignment to local %s' % var)
        self.out.append('%s %s %s;' % (self.e(left, True), op, self.e(right)))


def method_lines(path, name):
    lines = open(path, encoding='utf-8-sig').read().split('\n')
    start = next(i for i, l in enumerate(lines) if re.match(r'^\t(private|protected|public)? ?void %s\(\)' % name, l))
    assert lines[start + 1].strip() == '{'
    body = []
    for l in lines[start + 2:]:
        if l == '\t}':
            break
        body.append(l.strip())
    return body


def statements(lines):
    """C# statements, multi-line ones (array initializers) joined; string literals are left untouched."""
    buf = ''
    for l in lines:
        if not l or l.startswith('//'):
            continue
        buf = buf + ' ' + l if buf else l
        code = re.sub(r'"(?:[^"\\]|\\.)*"', '""', buf)
        if code.endswith(';') and code.count('{') == code.count('}'):
            yield buf
            buf = ''
    if buf:
        yield buf


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    cs, form, out = sys.argv[1:]
    conv = Converter(form)
    errors = 0
    for s in statements(method_lines(cs, 'InitializeComponent')):
        try:
            conv.statement(s)
        except (ValueError, IndexError) as ex:
            conv.out.append('#error designer_to_mcpp: %s: %s' % (ex, s))
            errors += 1
    if conv.temps:
        conv.out.append('#error designer_to_mcpp: unused temporaries %s' % ', '.join(sorted(conv.temps)))
        errors += 1
    # VS .NET 2003 reads source in the ANSI code page and converts S"..." literals to UTF-16 from it, so the
    # file is written in Windows-1252 (the XP VM's code page), not UTF-8.
    with open(out, 'w', newline='\r\n', encoding='cp1252') as f:
        f.write('// Generated by tools/designer_to_mcpp.py from ILSpy\'s C# of %s::InitializeComponent.\n' % form)
        f.write('\n'.join('\t\t\t' + l for l in conv.out) + '\n')
    print('%s: %d statements, %d not translated' % (out, len(conv.out), errors))
    sys.exit(1 if errors else 0)


if __name__ == '__main__':
    main()
