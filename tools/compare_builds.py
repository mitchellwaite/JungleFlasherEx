"""Compare two builds of src/ method by method, from their ildasm listings: the proof that a change to the
source (the port from MC++ to C++/CLI, a modification) changed only what it meant to.

Unlike il_compare.py, which compares the reference with its ilasm rebuild, this is for two builds that
VS compiled from different source: it ignores what moves when the source's lines or layout change
(.line directives, IL offsets, data addresses, metadata tokens), and keeps everything else. Pairs are
made by name (class, method name, and the overload's position among methods of that name), so it needs
the two builds' names to be the same.

Compared, after normalization:
  - each method's header (signature, flags, implementation flags) and body (.locals, every instruction
    with its operand, exception blocks, custom attributes, .vtentry); only branch targets keep a label
    (T<n>, the nth target), so code that only moved compares equal and a diff stays local. .maxstack is
    counted, not compared;
  - each class's declaration (flags, base type, interfaces, attributes, layout) and fields;
  - the global fields and the bytes of the data they point to (bytes that are addresses differ when the
    layout moves: check those by hand);
  - the manifest (assembly references, the assembly's attributes, resources) as a set, and the vtfixups.

The normalizations, each counted in the summary, are of things that differ without changing what runs:
  - .language directives (debug information) are dropped;
  - names that carry a build's numbering are masked: ?A0x<hash> (a unit's anonymous namespace, from its
    path), $PST<token> and $FD$<n> (the pointers to managed functions' native entry points);
  - a native string literal (a '??_C@' or 'unnamed-global' field) is named by its bytes, not its field;
    and `ldsflda <literal>; newobj String::.ctor(int8*)`, which builds a String from an ASCII literal at
    run time, is the `ldstr` of that text (counted: a change from one to the other is a difference in
    the counts, not in the bodies);
  - ldstr operands are compared as text (ildasm writes some as quoted strings, some as UTF-16 bytes);
  - a native enum in a signature or local is its underlying int32 (/clr writes the enum's type,
    /clr:oldSyntax wrote int32; same value, same size);
  - String::Concat of 5+ strings: MC++'s vararg Concat(object, object, object, object, ...) and C++/CLI's
    Concat(string[]) (with its array built in a temporary local) are one call with the same arguments in
    the same order. C++/CLI builds the array before it loads what precedes the Concat in the expression;
    when that is only loads, it is compared in MC++'s order and listed in the summary;
  - locals are named, not numbered (ldloc.2, ldloc.s x and ldloc x are `ldloc x`), and the Concat
    temporaries are left out of .locals; a branch's short and long forms (br.s, br) are one;
  - the custom attributes at the top of a method are compared as a set.

Usage: compare_builds.py <old.il> <new.il> <summary.txt> [<details.txt>]
The summary lists every difference by kind and method; the details file has a diff of each differing body.
"""
import collections
import difflib
import json
import re
import sys

SKIP = {'modopt', 'modreq', 'pinvokeimpl', 'marshal'}
# A wrapped line continues the statement before it unless it starts one of these (a vararg call's `...` doesn't).
NEW_STATEMENT = re.compile(r'^(IL_[0-9a-f]+:|\.[a-z]|\{|\}|catch\b|finally\b|fault\b|filter\b|handler\b)')
LABEL = re.compile(r'\bIL_[0-9a-f]+\b')
INSTR = re.compile(r'^(IL_[0-9a-f]+: )?(\S+)(?: (.*))?$')
NEWOBJ_STRING = 'newobj instance void [mscorlib]System.String::.ctor(int8*)'


def strip_comment(line):
    """The line without its // comment; // inside a "string" or a 'quoted name' is kept."""
    q = None
    i = 0
    while i < len(line):
        c = line[i]
        if q:
            if c == '\\':
                i += 1
            elif c == q:
                q = None
        elif c in '"\'':
            q = c
        elif line.startswith('//', i):
            return line[:i]
        i += 1
    return line


def collapse(s):
    """Runs of whitespace as one blank, outside "strings" and 'quoted names' (whose blanks are their text)."""
    out, q, i, blank = [], None, 0, False
    s = s.strip()
    while i < len(s):
        c = s[i]
        if q:
            out.append(c)
            if c == '\\' and i + 1 < len(s):
                out.append(s[i + 1])
                i += 1
            elif c == q:
                q = None
        elif c.isspace():
            blank = True
        else:
            if blank:
                out.append(' ')
                blank = False
            if c in '"\'':
                q = c
            out.append(c)
        i += 1
    return ''.join(out)


def statements(lines):
    """Join an ildasm block's wrapped lines into statements, whitespace collapsed outside literals."""
    out = []
    for raw in lines:
        s = collapse(strip_comment(raw))
        if not s or s.startswith('.line '):
            continue
        if out and not NEW_STATEMENT.match(s):
            out[-1] += ' ' + s
        else:
            out.append(s)
    return out


BRANCHES = {'br', 'brfalse', 'brtrue', 'beq', 'bne.un', 'bge', 'bge.un', 'bgt', 'bgt.un', 'ble', 'ble.un', 'blt',
            'blt.un', 'leave'}
CONCAT_ARRAY = 'call string [mscorlib]System.String::Concat(string[])'
VARARG_CONCAT = re.compile(r'^vararg string \[mscorlib\]System\.String::Concat\(object, object, object, object, \.\.\., '
                           r'(.*)\)$')


class Item:
    """A statement of a method body: an instruction (label, opcode, operand) or a directive (op None, arg its text).
    aliases: the labels of instructions removed in its favour, which branches may still name."""
    __slots__ = ('label', 'op', 'arg', 'aliases')

    def __init__(self, s):
        m = re.match(r'^(IL_[0-9a-f]+): (\S+)(?: (.*))?$', s)
        if m:
            self.label, self.op, self.arg = m.group(1), m.group(2), m.group(3)
        else:
            self.label, self.op, self.arg = None, None, s
        self.aliases = []

    def text(self):
        return (self.op + (' ' + self.arg if self.arg else '')) if self.op else self.arg


def ldc_value(it):
    if not it.op or not it.op.startswith('ldc.i4'):
        return None
    if it.op in ('ldc.i4.m1', 'ldc.i4.M1'):
        return -1
    m = re.match(r'^ldc\.i4\.(\d)$', it.op)
    if m:
        return int(m.group(1))
    if it.op in ('ldc.i4', 'ldc.i4.s'):
        return int(it.arg, 0)
    return None


def local_ref(it, names=()):
    """The local an ldloc/stloc/ldloca names: its name (ildasm calls an unnamed one V_<index>)."""
    if not it.op:
        return None
    m = re.match(r'^(ldloc|stloc|ldloca)(?:\.([0-3]))?(\.s)?$', it.op)
    if not m:
        return None
    if m.group(2) is not None:
        i = int(m.group(2))
        return names[i] if i < len(names) else 'V_%d' % i
    if it.arg and it.arg.isdigit():
        i = int(it.arg)
        return names[i] if i < len(names) else 'V_%d' % i
    return it.arg


def split_top(s):
    """Split at the commas outside (), [], <> and quotes."""
    out, depth, q, cur = [], 0, None, ''
    for c in s:
        if q:
            q = None if c == q else q
        elif c == "'":
            q = c
        elif c in '([<':
            depth += 1
        elif c in ')]>':
            depth -= 1
        elif c == ',' and depth == 0:
            out.append(cur)
            cur = ''
            continue
        cur += c
    out.append(cur)
    return out


def locals_of(items):
    decl = next((it for it in items if not it.op and it.arg.startswith('.locals')), None)
    if decl is None:
        return None, []
    body = decl.arg[decl.arg.index('(') + 1:decl.arg.rindex(')')]
    entries = []
    for e in split_top(body):
        m = re.match(r'^\[(\d+)\] (.*) (\S+)$', e.strip())
        entries.append((m.group(2), m.group(3)))
    return decl, entries


PURE = ('ldarg', 'ldloc', 'ldc.', 'ldfld', 'ldsfld', 'ldstr', 'ldnull', 'ldflda', 'ldsflda', 'ldarga', 'ldloca')


def pure(it):
    """An instruction that only loads: running it before or after another changes nothing."""
    return it.op is not None and it.op.startswith(PURE)


def concat_n(n):
    return 'string [mscorlib]System.String::Concat(%s)' % ', '.join(['string'] * n)


def number_items(items):
    """The statements' text. Only branch targets keep a label, T<n> for the nth target in the body, and branches
    name them so: an instruction added or removed elsewhere renumbers nothing, and a diff stays where it is."""
    refs = set()
    for it in items:
        if it.op and it.arg:
            refs.update(LABEL.findall(it.arg))
    labels = {}
    for it in items:
        if it.op:
            mine = ([it.label] if it.label else []) + it.aliases
            if refs.intersection(mine):
                name = 'T%d' % (len(set(labels.values())) + 1)
                for lab in mine:
                    labels[lab] = name
    out = []
    for it in items:
        if it.op:
            arg = LABEL.sub(lambda m: labels.get(m.group(0), m.group(0)), it.arg) if it.arg else None
            mine = labels.get(it.label) or next((labels[a] for a in it.aliases if a in labels), None)
            out.append('%s%s%s' % (mine + ': ' if mine else '', it.op, ' ' + arg if arg else ''))
        else:
            out.append(it.arg)
    return out


def method_name(header):
    for m in re.finditer(r"('[^']*'|[^\s(\[\]]+)\(", header):
        if m.group(1) not in SKIP:
            return m.group(1)
    return '?'


ESCAPES = {'t': '\t', 'n': '\n', 'r': '\r', 'a': '\a', 'b': '\b', 'f': '\f', 'v': '\v', '"': '"', "'": "'",
           '\\': '\\', '?': '?'}


def ildasm_string(arg):
    """The text of an ldstr operand as ildasm writes it: "..." (+ "..."), or bytearray (UTF-16LE)."""
    if arg.startswith('bytearray'):
        return bytes.fromhex(arg[arg.index('(') + 1:arg.rindex(')')].replace(' ', '')).decode('utf-16-le')
    out = []
    for piece in re.findall(r'"((?:[^"\\]|\\.)*)"', arg):
        i = 0
        while i < len(piece):
            c = piece[i]
            if c == '\\':
                n = piece[i + 1]
                if n in '01234567':
                    j = i + 1
                    while j < len(piece) and j < i + 4 and piece[j] in '01234567':
                        j += 1
                    out.append(chr(int(piece[i + 1:j], 8)))
                    i = j
                    continue
                out.append(ESCAPES.get(n, n))
                i += 2
                continue
            out.append(c)
            i += 1
    return ''.join(out)


class Listing:
    def __init__(self, path):
        self.methods = collections.OrderedDict()   # key -> (header, body statements)
        self.classes = {}                           # class path -> declaration statements
        self.fields = collections.OrderedDict()     # (class path, field name) -> declaration
        self.data = {}                              # D_xxxx label -> bytes
        self.field_data = {}                        # (class path, field name) -> its data label
        self.manifest = []                          # statements outside classes and methods, not data/fields
        self.vtfixups = 0
        self.norm = collections.Counter()           # normalizations made
        self.parse(path)
        self.normalize()

    def parse(self, path):
        lines = open(path, encoding='utf-8-sig', errors='replace').read().split('\n')
        classes = []
        i = 0
        counts = collections.Counter()
        while i < len(lines):
            line = lines[i]
            s = line.strip()
            if s.startswith('.class '):
                # The declaration runs to its opening brace.
                j = i
                while lines[j].strip() != '{':
                    j += 1
                decl = statements(lines[i:j])
                name = strip_comment(s).split()[-1]     # the .class line's last word; `extends` is on the next
                classes.append(name)
                path_ = '/'.join(classes)
                # Attributes and layout follow the brace, before the members; ildasm lists each class twice
                # (declarations, then members), with its attributes the second time.
                k = j + 1
                attrs = []
                while (lines[k].strip().startswith(('.custom', '.pack', '.size'))
                       or (attrs and not lines[k].strip().startswith(('.', '}')))):
                    attrs.append(lines[k])
                    k += 1
                full = decl + sorted(statements(attrs))
                if len(full) >= len(self.classes.get(path_, [])):
                    self.classes[path_] = full
                i = k
                continue
            if re.match(r'^\s*\} // end of class ', line):
                classes.pop()
            elif s.startswith('.method '):
                j = i
                while lines[j].strip() != '{':
                    j += 1
                header = ' '.join(statements(lines[i:j]))
                k = j + 1
                while not re.match(r'^\s*\} // end of (global )?method ', lines[k]):
                    k += 1
                body = statements(lines[j + 1:k])
                cls = '/'.join(classes) or '<Module>'
                name = method_name(header)
                counts[(cls, name)] += 1
                key = '%s::%s' % (cls, name) + ('#%d' % counts[(cls, name)] if counts[(cls, name)] > 1 else '')
                self.methods[key] = (header, body)
                i = k
            elif s.startswith('.field '):
                decl = collapse(strip_comment(s))
                m = re.search(r" at (D_[0-9A-F]+)$", decl)
                decl_n = re.sub(r' at D_[0-9A-F]+$', ' at D_', decl)
                name = re.sub(r' at D_$', '', decl_n).split()[-1]
                cls = '/'.join(classes) or '<Module>'
                self.fields[(cls, name)] = decl_n
                if m:
                    self.field_data[(cls, name)] = m.group(1)
            elif s.startswith('.data '):
                m = re.match(r'\.data (?:cil )?(D_[0-9A-F]+) = (.*)$', strip_comment(s).strip())
                label, rest = m.group(1), m.group(2)
                if rest.startswith('bytearray'):
                    hexes = rest[rest.index('(') + 1:]
                    while ')' not in hexes:
                        i += 1
                        hexes += ' ' + strip_comment(lines[i]).strip()
                    self.data[label] = bytes.fromhex(hexes[:hexes.index(')')].replace(' ', ''))
                else:
                    m2 = re.match(r'int8\[(\d+)\]', rest)
                    self.data[label] = bytes(int(m2.group(1))) if m2 else rest.encode()
            elif s.startswith('.vtfixup '):
                self.vtfixups += 1
            elif not classes and s and not s.startswith('//'):
                st = collapse(strip_comment(s))
                if st:
                    self.manifest.append(st)
            i += 1
        self.manifest = statements(self.manifest)

    # -- normalization ------------------------------------------------------------------------------------

    def literal(self, name):
        """The text of a native string literal field (by its name), or None."""
        if not (name.startswith("'??_C@") or 'unnamed-global' in name):
            return None
        label = self.field_data.get(('<Module>', name))
        if label is None:
            return None
        return self.data.get(label, b'').split(b'\0')[0]

    def type_text(self, s):
        """Masks in a signature, a local or an operand: native enums as int32, the ?A0x path hash."""
        def enum(m):
            if m.group(1) in self.enums:
                self.norm['native enum written as its type, compared as int32'] += 1
                return 'int32'
            return m.group(0)
        s = re.sub(r"valuetype ((?:'[^']*'|[^\s,()'*&])+)", enum, s)
        s = re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)
        s = re.sub(r'\$PST[0-9A-F]{8}', '$PST', s)     # a native entry point's pointer names its token
        s = re.sub(r'\$FD\$[0-9A-F]+\$PST', '$FD$PST', s)  # and some are numbered
        return s

    def concat_arrays(self, items, names, key):
        """C++/CLI's String::Concat of 5+ strings: `ldc N; newarr String; stloc T`, then for each argument
        `ldloc T; ldc i; <argument>; stelem.ref`, then `ldloc T; call Concat(string[])`. Kept: the arguments, in
        order, and the call, as MC++'s vararg Concat pushed them. Innermost first, so nested ones are gone when
        the outer one is read. C++/CLI builds the array before it loads what comes before the Concat in the
        expression (the receiver of AppendText, say): when those instructions are only loads (no call, no branch
        to them), they go back before the arguments, and the method is listed (self.reordered); otherwise the
        Concat is left as it is, a difference. The removed instructions' labels go to the instruction that
        takes their place."""
        refs = set()
        for it in items:
            if it.op and it.arg:
                refs.update(LABEL.findall(it.arg))
        starts = [k for k in range(len(items) - 2)
                  if items[k + 1].text() == 'newarr [mscorlib]System.String' and ldc_value(items[k]) is not None
                  and items[k + 2].op in ('stloc', 'stloc.s', 'stloc.0', 'stloc.1', 'stloc.2', 'stloc.3')]
        temps = []

        def is_ldloc(idx, t):
            return idx < len(items) and items[idx].op is not None and items[idx].op.startswith('ldloc') \
                and local_ref(items[idx], names) == t

        for k in reversed(starts):
            t = local_ref(items[k + 2], names)
            n = ldc_value(items[k])
            end = next((j for j in range(k + 3, len(items) - 1)
                        if is_ldloc(j, t) and items[j + 1].text() == CONCAT_ARRAY), None)
            if end is None:
                continue
            pos, elements = k + 3, []
            for e in range(n):
                if not (is_ldloc(pos, t) and pos + 1 < end and ldc_value(items[pos + 1]) == e):
                    break
                if e < n - 1:
                    j = pos + 2
                    while j < end and not (items[j].op == 'stelem.ref' and is_ldloc(j + 1, t)):
                        j += 1
                else:
                    j = max([x for x in range(pos + 2, end) if items[x].op == 'stelem.ref'] or [end])
                if j >= end or j == pos + 2:
                    break
                elements.append((pos, j))       # ldloc T, ldc e at pos, pos+1; the argument; stelem.ref at j
                pos = j + 1
            else:
                moved = items[pos:end]
                if moved and not all(pure(x) for x in moved):
                    continue
                if any(x.label in refs or set(x.aliases) & refs for x in moved + [items[end]]):
                    continue
                call = items[end + 1]
                call.arg = concat_n(n)
                args = [items[x] for p, j in elements for x in range(p + 2, j)]
                seq = moved + args + [call]
                # Where the removed instructions' labels go.
                target = {k: seq[0], k + 1: seq[0], k + 2: seq[0], end: call}
                for e, (p, j) in enumerate(elements):
                    target[p] = target[p + 1] = items[p + 2]
                    target[j] = items[elements[e + 1][0] + 2] if e + 1 < len(elements) else call
                for idx, dest in target.items():
                    dest.aliases.extend(([items[idx].label] if items[idx].label else []) + items[idx].aliases)
                items[k:end + 2] = seq
                temps.append(t)
                self.norm['String::Concat of 5+ strings: vararg Concat(object x4, ...) (old) or Concat(string[]) '
                          '(new), compared as one call'] += 1
                if moved:
                    self.norm['  of which the array is built before loads that precede the Concat (C++/CLI), '
                              'compared in the order MC++ ran them'] += 1
                    self.reordered[key].append(' '.join(x.text() for x in moved))
        self.concat_temps = temps
        return items

    def canonical_locals(self, items, names):
        """Locals by name, and C++/CLI's Concat temporaries (string[] V_n, nothing else uses them) left out: so an
        added temporary doesn't renumber the others. ldloc.0, ldloc.s x and ldloc x are all `ldloc x`."""
        decl, entries = locals_of(items)
        if decl is None:
            return items
        used = collections.Counter(local_ref(it, names) for it in items if it.op and local_ref(it, names) is not None)
        drop = {t for t in self.concat_temps if t is not None and used[t] == 0}
        canon = {}
        kept = []
        for idx, (typ, name) in enumerate(entries):
            if name in drop and typ == 'string[]' and re.match(r'^V_\d+$', name):
                continue
            new = 'V_%d' % len(kept) if re.match(r'^V_\d+$', name) else name
            canon[name] = new
            kept.append('%s %s' % (typ, new))
        if len(kept) < len(entries):
            self.norm['Concat temporaries (string[]) left out of .locals'] += len(entries) - len(kept)
        decl.arg = decl.arg[:decl.arg.index('(')] + '(' + ', '.join(kept) + ')'
        decl.arg = decl.arg.replace('.locals init (', '.locals init(').replace('.locals (', '.locals(')
        for it in items:
            if it.op and re.match(r'^(ldloc|stloc|ldloca)(\.s|\.[0-3])?$', it.op):
                ref = local_ref(it, names)
                it.op = it.op.split('.')[0]
                it.arg = canon.get(ref, ref)
        return items

    def normalize(self):
        self.enums = {p for p, d in self.classes.items() if 'extends [mscorlib]System.Enum' in d[0]}
        self.maxstack = {}
        self.reordered = collections.defaultdict(list)     # method -> the loads C++/CLI moved after an array
        for key, (header, body) in list(self.methods.items()):
            items = []
            customs = []
            for s in body:
                if s.startswith('.language '):
                    self.norm['.language directive dropped'] += 1
                    continue
                if s.startswith('.maxstack '):
                    self.maxstack[key] = s
                    continue
                if s.startswith('.custom ') and not any(it.op for it in items):
                    customs.append(self.type_text(s))
                    continue
                it = Item(s)
                if it.op == 'ldsflda' and it.arg:
                    text = self.literal(it.arg.split()[-1])
                    if text is not None:
                        it.arg = 'native %s' % json.dumps(text.decode('latin-1'))
                elif it.op == 'ldstr':
                    it.arg = json.dumps(ildasm_string(it.arg))
                elif (it.text() == NEWOBJ_STRING and items and items[-1].op == 'ldsflda'
                      and items[-1].arg.startswith('native ')):
                    text = json.loads(items[-1].arg[len('native '):])
                    if all(ord(c) < 0x80 for c in text):
                        self.norm['native literal made a String at run time (newobj String(int8*)), compared as '
                                  'ldstr'] += 1
                        items[-1].op, items[-1].arg = 'ldstr', json.dumps(text)
                        if it.label:
                            items[-1].aliases.append(it.label)
                        continue
                items.append(it)
            names = [n for _, n in locals_of(items)[1]]
            items = self.concat_arrays(items, names, key)
            items = self.canonical_locals(items, names)
            for it in items:
                if it.op and it.op.endswith('.s') and it.op[:-2] in BRANCHES:
                    it.op = it.op[:-2]
                if it.op == 'call' and it.arg:
                    m = VARARG_CONCAT.match(it.arg)
                    if m and all(t == 'string' for t in m.group(1).split(', ')):
                        self.norm['String::Concat of 5+ strings: vararg Concat(object x4, ...) (old) or Concat(string[]) '
                                  '(new), compared as one call'] += 1
                        it.arg = concat_n(4 + len(m.group(1).split(', ')))
            self.methods[key] = (self.type_text(header), sorted(customs) + [self.type_text(s) for s in number_items(items)])
        fields = collections.OrderedDict()
        for (cls, name), decl in self.fields.items():
            text = self.literal(name) if cls == '<Module>' else None
            if text is not None:
                k = ('<Module>', 'native literal %s' % json.dumps(text.decode('latin-1')))
                fields[k] = 'native literal'
            else:
                k = (cls, self.type_text(name))
                fields[k] = self.type_text(decl)
                if (cls, name) in self.field_data:
                    self.field_data[k] = self.field_data[(cls, name)]
        self.fields = fields


def flags_only(h1, h2):
    """The header words that differ, if the two headers differ only in flag words."""
    a, b = collections.Counter(h1.split()), collections.Counter(h2.split())
    removed, added = a - b, b - a
    words = set(removed) | set(added)
    if words and all(re.match(r'^[a-z]+$', w) for w in words):
        return sorted('-' + w for w in removed) + sorted('+' + w for w in added)
    return None


def main():
    old, new = Listing(sys.argv[1]), Listing(sys.argv[2])
    out = []
    details = []

    out.append('old: %s\nnew: %s\n' % (sys.argv[1], sys.argv[2]))
    out.append('Normalizations (old / new):')
    for k in sorted(set(old.norm) | set(new.norm), key=lambda k: 'String::Concat of 5+~' if k.startswith('  ') else k):
        out.append('  %-100s %6d / %d' % (k, old.norm[k], new.norm[k]))
    out.append('')

    # Methods.
    keys_old, keys_new = list(old.methods), list(new.methods)
    only_old = [k for k in keys_old if k not in new.methods]
    only_new = [k for k in keys_new if k not in old.methods]
    identical, flag_diff, body_diff = [], collections.defaultdict(list), []
    for k in keys_old:
        if k not in new.methods:
            continue
        (h1, b1), (h2, b2) = old.methods[k], new.methods[k]
        fl = None
        if h1 != h2:
            fl = flags_only(h1, h2)
            if fl is None:
                body_diff.append(k)
                details.append('=== %s (header and body)\n--- %s\n+++ %s' % (k, h1, h2))
                details.extend(difflib.unified_diff(b1, b2, 'old', 'new', lineterm='', n=3))
                continue
        if b1 != b2:
            body_diff.append(k)
            details.append('=== %s%s' % (k, ' (flags %s)' % ' '.join(fl) if fl else ''))
            details.extend(difflib.unified_diff(b1, b2, 'old', 'new', lineterm='', n=3))
        elif fl:
            flag_diff[' '.join(fl)].append(k)
        else:
            identical.append(k)

    out.append('Methods: %d in old, %d in new' % (len(keys_old), len(keys_new)))
    out.append('  identical:                     %d' % len(identical))
    for fl, ks in sorted(flag_diff.items()):
        out.append('  identical but for flags %-6s %d' % (fl + ':', len(ks)))
    out.append('  body or signature different:  %d' % len(body_diff))
    out.append('  only in old:                   %d' % len(only_old))
    out.append('  only in new:                   %d' % len(only_new))
    out.append('')
    out.append('Different bodies or signatures (diffs in the details file):')
    out.extend('  ' + k for k in body_diff)
    out.append('Only in old:')
    out.extend('  ' + k for k in only_old)
    out.append('Only in new:')
    out.extend('  ' + k for k in only_new)
    for label, lst in (('old', old), ('new', new)):
        if lst.reordered:
            out.append('Concat arrays built before loads that precede the Concat (%s), %d places in %d methods; '
                       'the loads moved:' % (label, sum(map(len, lst.reordered.values())), len(lst.reordered)))
            for k, loads in lst.reordered.items():
                out.append('  %s: %s' % (k, '; '.join('%s x%d' % (l, loads.count(l)) for l in sorted(set(loads)))))
    ms = [k for k in old.maxstack if k in new.maxstack and old.maxstack[k] != new.maxstack[k]]
    out.append('.maxstack (the stack depth a body needs, not compared) differs in %d methods' % len(ms))
    for fl, ks in sorted(flag_diff.items()):
        out.append('Flags %s on %d methods, by class:' % (fl, len(ks)))
        by_cls = collections.Counter(k.split('::')[0] for k in ks)
        out.extend('  %s: %d' % kv for kv in sorted(by_cls.items()))
    for k in only_old:
        details.append('=== only in old: %s\n%s' % (k, old.methods[k][0]))
        details.extend(old.methods[k][1])
    for k in only_new:
        details.append('=== only in new: %s\n%s' % (k, new.methods[k][0]))
        details.extend(new.methods[k][1])

    # Classes.
    out.append('')
    cls_diff = [c for c in old.classes if c in new.classes and old.classes[c] != new.classes[c]]
    out.append('Classes: %d in old, %d in new; declarations different: %d; only in old: %d; only in new: %d' % (
        len(old.classes), len(new.classes), len(cls_diff),
        len([c for c in old.classes if c not in new.classes]), len([c for c in new.classes if c not in old.classes])))
    for c in cls_diff:
        out.append('  %s' % c)
        out.extend('    ' + l for l in difflib.unified_diff(old.classes[c], new.classes[c], 'old', 'new', lineterm='', n=0)
                   if not l.startswith(('---', '+++', '@@')))
    for c in old.classes:
        if c not in new.classes:
            out.append('  only in old: ' + c)
    for c in new.classes:
        if c not in old.classes:
            out.append('  only in new: ' + c)

    # Fields: managed classes' fields by declaration, globals with their data.
    out.append('')
    f_only_old = [k for k in old.fields if k not in new.fields]
    f_only_new = [k for k in new.fields if k not in old.fields]
    f_diff = [k for k in old.fields if k in new.fields and old.fields[k] != new.fields[k]]
    data_diff = []
    for k in old.fields:
        if k in new.fields and k in old.field_data and k in new.field_data:
            d1, d2 = old.data.get(old.field_data[k], b''), new.data.get(new.field_data[k], b'')
            n = min(len(d1), len(d2))
            if d1[:n] != d2[:n]:
                data_diff.append(k)
    out.append('Fields: %d in old, %d in new; declarations different: %d; only in old: %d; only in new: %d; '
               'global data different: %d' % (len(old.fields), len(new.fields), len(f_diff), len(f_only_old),
                                               len(f_only_new), len(data_diff)))
    for k in f_diff:
        out.append('  different: %s::%s\n    old: %s\n    new: %s' % (k[0], k[1], old.fields[k], new.fields[k]))
    for label, ks in (('only in old', f_only_old), ('only in new', f_only_new)):
        for k in ks:
            out.append('  %s: %s::%s' % (label, k[0], k[1]))
    for k in data_diff:
        out.append('  data different: %s::%s' % k)

    # Manifest and vtfixups.
    out.append('')
    # As sets: the order of the assembly's attributes doesn't matter.
    m_old, m_new = collections.Counter(old.manifest), collections.Counter(new.manifest)
    man = ['-' + l for l in sorted((m_old - m_new).elements())] + ['+' + l for l in sorted((m_new - m_old).elements())]
    out.append('Manifest (references, assembly attributes, resources, module): %s' % (
        'identical' if not man else '%d statements different' % len(man)))
    out.extend('  ' + l for l in man)
    out.append('vtfixups (native entry points of managed functions): %d in old, %d in new' % (
        old.vtfixups, new.vtfixups))

    open(sys.argv[3], 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    if len(sys.argv) > 4:
        open(sys.argv[4], 'w', encoding='utf-8', newline='\n').write('\n'.join(details) + '\n')
    print('\n'.join(out[:out.index('Different bodies or signatures (diffs in the details file):')]))


if __name__ == '__main__':
    main()
