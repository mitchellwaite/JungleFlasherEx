#!/usr/bin/env python3
"""Rename class members, designer components and types in src\\JungleFlasher from a map.

usage: rename_members.py <map.tsv> [--dry-run | --preview=<dir>]

--dry-run prints what it would change; --preview writes the changed files to <dir> instead of in place.

<map.tsv> has one line per name, tab-separated: kind, class, old, new (and anything after, ignored).
kind is method, field, control (a designer component) or type (class "-"). Lines starting with # are
comments. Lines of kind param, local and member are rename_scoped.py's and skipped here.

What it changes:

* the sources (*.h, *.cpp; not the generated *.inc): every identifier token in code and comments that names
  a mapped member. Which class's member a token names is decided the way C++ does for this code: after
  "Class::", that class; after "this->", the class the code is in; after "x->" or "x.", the class x is
  declared as ("Class* x" earlier in the file); bare, the class the code is in (Form1.h is Form1's,
  FreeKey.h FreeKey's..., Form1.cpp Form1's apart from Class0's body). String literals are left alone,
  except, for a renamed designer component, the strings in its class's InitializeComponent that are its
  name or start with "name." (its Name property and its resource names, such as "pictureBox3.Image");
* the forms' .resx: entries "old.Property" of renamed components. de4dot renamed some components
  (menuItem_N for the author's menuItemK): their entries carry the author's names, paired with the fields
  by type, by Modifiers (a public field gets the Public entry), then in number order;
* tools\\pairs.txt: the candidate (left) side of renamed types and members;
* the comments of tools\\form1_data.txt, which name the Form1 methods that use each block.

It refuses a map whose new names clash: with each other within a class, with an identifier the sources
already use, or with an old name. Prints what it changed and every member reference it could not resolve.
"""
import collections
import glob
import os
import re
import sys

SRC = 'src/JungleFlasher/'
PAIRS = 'tools/pairs.txt'
LIST_COMMENTS = [('tools/form1_data.txt', 'Form1')]
CLASSES = {'Form1', 'DataBaseView', 'FreeKey', 'FixSerial', 'DumpFile', 'KeyCR', 'Common_Barcode', 'Donate',
           'Job_history', 'ProjectName', 'Welcome', 'WorkingFolder', 'Class0'}
TOK = re.compile(r'//[^\n]*|/\*.*?\*/|[LS]?"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|\d[\w.]*|[A-Za-z_]\w*|->|::|\S',
                 re.S)
IDENT = re.compile(r'[A-Za-z_]\w*')


def load(path):
    members = collections.defaultdict(dict)   # class -> old -> new
    kinds = collections.defaultdict(dict)     # class -> old -> kind
    types = {}
    for ln, line in enumerate(open(path, encoding='utf-8-sig'), 1):
        line = line.rstrip('\r\n')
        if not line.strip() or line.startswith('#'):
            continue
        f = line.split('\t')
        if len(f) < 4:
            sys.exit('%s:%d: expected kind, class, old, new' % (path, ln))
        kind, cls, old, new = f[:4]
        if kind in ('param', 'local', 'member'):
            continue
        if not IDENT.fullmatch(new) or not IDENT.fullmatch(old):
            sys.exit('%s:%d: not an identifier: %r -> %r' % (path, ln, old, new))
        if kind == 'type':
            types[old] = new
        else:
            if old in members[cls] and members[cls][old] != new:
                sys.exit('%s:%d: %s::%s mapped twice' % (path, ln, cls, old))
            members[cls][old] = new
            kinds[cls][old] = kind
    return members, kinds, types


def brace_region(text, start):
    """(open, close) offsets of the brace block that starts at the first '{' at or after start."""
    i = text.index('{', start)
    depth = 0
    for m in TOK.finditer(text, i):
        s = m.group()
        if s == '{':
            depth += 1
        elif s == '}':
            depth -= 1
            if depth == 0:
                return i, m.end()
    raise ValueError('unbalanced braces from %d' % i)


def scopes(fn, text):
    """[(start, end, class)] for the file, innermost last."""
    base = os.path.basename(fn)
    stem = os.path.splitext(base)[0]
    out = []
    if stem in CLASSES:
        out.append((0, len(text), stem))
    m = re.search(r'__gc class Class0\b', text)
    if m:
        a, b = brace_region(text, m.end())
        out.append((m.start(), b, 'Class0'))
    return out


def scope_at(sc, pos):
    cls = None
    for a, b, c in sc:
        if a <= pos < b:
            cls = c
    return cls


def check(members, kinds, types, files):
    """Refuse clashes. Returns the set of identifiers in the sources."""
    used = set()
    for fn in files:
        text = open(fn, encoding='cp1252').read()
        for m in TOK.finditer(text):
            s = m.group()
            if s.startswith('//') or s.startswith('/*'):
                continue  # comments may mention anything
            if IDENT.fullmatch(s):
                used.add(s)
    olds = set(types)
    for cls in members:
        olds |= set(members[cls])
    errors = []
    for cls, mp in list(members.items()) + [('(types)', types)]:
        seen = {}
        for old, new in mp.items():
            if new in seen:
                errors.append('%s: %s and %s both become %s' % (cls, seen[new], old, new))
            seen[new] = old
            if new in used and new not in olds and not (new == 'components' and old.startswith('container_')):
                errors.append('%s: %s -> %s, which the sources already use' % (cls, old, new))
            if new in olds and new != old and not (new == 'components'):
                errors.append('%s: %s -> %s, which is an old name' % (cls, old, new))
    return errors


def decl_types(text):
    """[(pos, var, class)] for 'Class* var' declarations of the program's classes."""
    return [(m.start(), m.group(2), m.group(1))
            for m in re.finditer(r'\b(%s)\s*\*\s*([A-Za-z_]\w*)' % '|'.join(sorted(CLASSES)), text)]


def receiver_class(decls, var, pos):
    best = None
    for p, v, c in decls:
        if v == var:
            if p < pos:
                best = c
            elif best is None:
                best = c
                break
    return best


def rename_source(fn, members, kinds, types, report):
    raw = open(fn, 'rb').read()
    text = raw.decode('cp1252')
    sc = scopes(fn, text)
    decls = decl_types(text)
    init = {}  # class -> (start, end) of its InitializeComponent
    for m in re.finditer(r'\bvoid\s+InitializeComponent\s*\(\s*(?:void)?\s*\)', text):
        cls = scope_at(sc, m.start())
        if cls:
            init[cls] = brace_region(text, m.end())
    toks = list(TOK.finditer(text))
    out, last, n = [], 0, collections.Counter()

    def target(i, name, pos):
        """The class whose member the identifier token i names, or None if not ours."""
        prev = toks[i - 1].group() if i else ''
        if prev == '::':
            q = toks[i - 2].group() if i >= 2 else ''
            return q if q in CLASSES else None
        if prev in ('->', '.'):
            r = toks[i - 2].group() if i >= 2 else ''
            if r == 'this':
                return scope_at(sc, pos)
            if IDENT.fullmatch(r):
                c = receiver_class(decls, r, pos)
                if c:
                    return c
            owners = [c for c in members if name in members[c]]
            if owners:
                report.append('%s:%d: %s%s%s: receiver not resolved (%s)' % (
                    fn, text.count('\n', 0, pos) + 1, r, prev, name, ', '.join(sorted(owners))))
            return None
        return scope_at(sc, pos)

    for i, m in enumerate(toks):
        s, pos = m.group(), m.start()
        new = None
        if s.startswith('//') or s.startswith('/*'):
            cls = scope_at(sc, pos)

            def sub(mm, cls=cls):
                w = mm.group()
                before = s[:mm.start()]
                q = re.search(r'([A-Za-z_]\w*)::$', before)
                c = q.group(1) if q and q.group(1) in CLASSES else cls
                if w in types:
                    n['comment'] += 1
                    return types[w]
                if c and w in members.get(c, {}):
                    n['comment'] += 1
                    return members[c][w]
                return w
            new = IDENT.sub(sub, s)
        elif s[:1] in ('"', 'S', 'L') and s.endswith('"') and len(s) >= 2 and s[-1] == '"' and '"' in s[:2]:
            cls = scope_at(sc, pos)
            if cls in init and init[cls][0] <= pos < init[cls][1]:
                q = s.index('"')
                body = s[q + 1:-1]
                head = body.split('.', 1)[0]
                if kinds.get(cls, {}).get(head) == 'control' and (body == head or body.startswith(head + '.')):
                    new = s[:q + 1] + members[cls][head] + body[len(head):] + '"'
                    n['string'] += 1
        elif IDENT.fullmatch(s):
            if s in types and (i == 0 or toks[i - 1].group() not in ('->', '.')):
                new = types[s]
                n['type'] += 1
            else:
                c = target(i, s, pos)
                if c and s in members.get(c, {}):
                    new = members[c][s]
                    n[c] += 1
        if new is not None and new != s:
            out.append(text[last:pos])
            out.append(new)
            last = m.end()
    out.append(text[last:])
    result = ''.join(out)
    if result != text:
        result = '\n'.join(realign(a, b) for a, b in zip(text.split('\n'), result.split('\n')))
    return result, n


ALIGNED = re.compile(r'^(.*?\S)( {2,})(//.*)$')


def realign(old, new):
    """Keep a changed line's end-of-line comment at its old column (tabs at 4), where the code still fits."""
    if old == new:
        return new
    a, b = ALIGNED.match(old), ALIGNED.match(new)
    if not a or not b or a.group(1).count('"') % 2 or b.group(1).count('"') % 2:
        return new
    col = len((a.group(1) + a.group(2)).expandtabs(4))
    code = b.group(1)
    width = len(code.expandtabs(4))
    pad = col - width if width + 1 < col else 1
    return code + ' ' * pad + b.group(3)


def resx_map(cls, members, kinds, resx_text, header_text):
    """{entry prefix: new prefix} for the class's .resx."""
    entries = collections.defaultdict(dict)
    for m in re.finditer(r'<data name="([^".]+)\.([^"]+)"[^>]*>\s*<value>([^<]*)</value>', resx_text):
        entries[m.group(1)][m.group(2)] = m.group(3)
    for m in re.finditer(r'<data name="([^".]+)\.([^"]+)"', resx_text):
        entries[m.group(1)].setdefault(m.group(2), None)
    mp = {}
    comps = {o: n for o, n in members.get(cls, {}).items() if kinds[cls][o] == 'control'}
    for old, new in comps.items():
        if old in entries:
            mp[old] = new
    # de4dot's components: fields type_N, entries typeK
    access = {}
    for m in re.finditer(r'(private|public|protected):\s*[\w:]+\s*\*\s*(\w+);', header_text):
        access[m.group(2)] = m.group(1)
    fields = set(access)
    groups = collections.defaultdict(list)
    for old in comps:
        mm = re.fullmatch(r'([a-zA-Z]+)_(\d+)', old)
        if mm and old not in entries:
            groups[mm.group(1)].append(old)
    problems = []
    for typ, olds in groups.items():
        authors = [p for p in entries if re.fullmatch(re.escape(typ) + r'\d+', p) and p not in fields and p not in comps]
        if not authors and typ == 'container':
            continue  # the template's Container has no design-time entries
        if len(authors) != len(olds):
            problems.append('%s: %d %s fields, %d %sK entries' % (cls, len(olds), typ, len(authors), typ))
            continue
        key = lambda s: int(re.search(r'(\d+)$', s).group(1))
        for mod in ('Public', 'Private', 'Protected', 'Assembly', 'Family', None):
            fo = sorted((o for o in olds if (access.get(o, 'private').capitalize() == mod) or
                         (mod is None and access.get(o, 'private').capitalize() not in ('Public', 'Private', 'Protected'))), key=key)
            au = sorted((a for a in authors if entries[a].get('Modifiers') == mod), key=key)
            if mod is None:
                continue
            for o, a in zip(fo, au):
                mp[a] = comps[o]
            if len(fo) != len(au):
                problems.append('%s: %s %s: %d fields, %d entries' % (cls, typ, mod, len(fo), len(au)))
    return mp, problems


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    dry = '--dry-run' in sys.argv
    members, kinds, types = load(args[0])
    files = sorted(glob.glob(SRC + '*.h') + glob.glob(SRC + '*.cpp'))
    errors = check(members, kinds, types, files)
    if errors:
        print('refused:')
        for e in errors:
            print('  ' + e)
        sys.exit(1)
    report, total = [], collections.Counter()
    results = {}
    for fn in files:
        new, n = rename_source(fn, members, kinds, types, report)
        total.update(n)
        results[fn] = new
    resx = {}
    for cls in sorted(members):
        rp = SRC + cls + '.resx'
        if not os.path.exists(rp):
            continue
        t = open(rp, 'rb').read().decode('utf-8')
        mp, problems = resx_map(cls, members, kinds, t, open(SRC + cls + '.h', encoding='cp1252').read())
        report.extend(problems)
        k = 0

        def sub(m):
            nonlocal k
            if m.group(1) in mp:
                k += 1
                return '<data name="%s.' % mp[m.group(1)]
            return m.group(0)
        resx[rp] = re.sub(r'<data name="([^".]+)\.', sub, t)
        total['resx'] += k
    # the generators' lists: their comments name the Form1 methods that use each block
    for fn, cls in LIST_COMMENTS:
        t = open(fn, 'rb').read().decode('utf-8')
        k = 0

        def lsub(m, cls=cls):
            nonlocal k
            w = m.group()
            if w in members.get(cls, {}):
                k += 1
                return members[cls][w]
            return types.get(w, w)
        results[fn] = re.sub(r'(?m)^#.*$', lambda line: IDENT.sub(lsub, line.group()), t)
        total['lists'] += k
    pairs = open(PAIRS, 'rb').read().decode('utf-8')

    def psub(m):
        left = m.group(1)
        mm = re.fullmatch(r'(?:([\w]+)\.)?(\w+)(?:::(\w+))?', left.strip())
        if not mm:
            return m.group(0)
        ns, cls, mem = mm.groups()
        if mem and mem in members.get(cls, {}):
            mem = members[cls][mem]
        if cls in types:
            cls = types[cls]
        return (ns + '.' if ns else '') + cls + ('::' + mem if mem else '') + ' ='
    new_pairs = re.sub(r'^([^#\n=][^=\n]*?) =', psub, pairs, flags=re.M)
    for k, v in sorted(total.items()):
        print('%-16s %6d' % (k, v))
    for r in report:
        print('  ' + r)
    if dry:
        return
    preview = next((a.split('=', 1)[1] for a in sys.argv[1:] if a.startswith('--preview=')), None)

    def dest(fn):
        if not preview:
            return fn
        os.makedirs(preview, exist_ok=True)
        return os.path.join(preview, os.path.basename(fn))
    for fn, t in results.items():
        enc = 'utf-8' if fn.startswith('tools/') else 'cp1252'
        if t != open(fn, 'rb').read().decode(enc):
            open(dest(fn), 'wb').write(t.encode(enc))
    for fn, t in resx.items():
        if t != open(fn, 'rb').read().decode('utf-8'):
            open(dest(fn), 'wb').write(t.encode('utf-8'))
    if new_pairs != pairs:
        open(dest(PAIRS), 'wb').write(new_pairs.encode('utf-8'))


if __name__ == '__main__':
    main()
