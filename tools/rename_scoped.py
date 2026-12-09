#!/usr/bin/env python3
"""Rename parameters, locals and native struct members in src\\JungleFlasher from a map.

usage: rename_scoped.py <map.tsv> [--dry-run]

<map.tsv> is tools\\renames.tsv: kind, class, old, new (and a description, ignored). This tool takes the lines
of kind param, local and member; rename_members.py takes the others.

* param, local: class is the function, Class::Function for a method (Form1::FormatHexDump) or ::Function for
  a global function. The old name is renamed, in code and comments, in the function's definition (its
  signature and body); a parameter also in the function's separate declarations (a method defined outside
  its class, a global function's prototype).
* member: class is the native struct (structs.h's AtaChannelInfo...). The old name is renamed in the
  struct's declaration and in every member access, ".old" or "->old", in the sources. The map may only
  name members no other struct or class has.

It refuses a new name the function already uses (whole word, anywhere in its text), a function it finds
defined more than once or not at all, and an old name it doesn't find. A local's name can move the TypeDef
of a type new to its unit, which VS .NET 2003 emits in a hash order of the locals' names
(DECOMPILATION.md, "Names in hash order"): this tool doesn't check that, match_program.py does.
Files keep their encoding (Windows-1252) and line endings; end-of-line comments keep their columns.
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rename_members import realign  # noqa: E402

SRC = 'src/JungleFlasher/'
TOK = re.compile(r'//[^\n]*|/\*.*?\*/|[LS]?"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|\d[\w.]*|[A-Za-z_]\w*|->|::|\S',
                 re.S)
IDENT = re.compile(r'[A-Za-z_]\w*\Z')
KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'catch', 'else', 'case', 'new', 'delete', 'throw',
            'do', '__box', '__typeof', 'typeid', 'try'}
HEADER = {'Form1': 'Form1.h', 'FreeKey': 'FreeKey.h', 'FixSerial': 'FixSerial.h', 'DataBaseView': 'DataBaseView.h',
          'DumpFile': 'DumpFile.h', 'KeyCR': 'KeyCR.h', 'Common_Barcode': 'Common_Barcode.h', 'Donate': 'Donate.h',
          'Job_history': 'Job_history.h', 'ProjectName': 'ProjectName.h', 'Welcome': 'Welcome.h',
          'WorkingFolder': 'WorkingFolder.h'}


def load(path):
    out = []
    for ln, line in enumerate(open(path, encoding='utf-8-sig'), 1):
        f = line.rstrip('\r\n').split('\t')
        if line.startswith('#') or len(f) < 4 or f[0] not in ('param', 'local', 'member'):
            continue
        if not IDENT.match(f[2]) or not IDENT.match(f[3]):
            sys.exit('%s:%d: not an identifier: %r -> %r' % (path, ln, f[2], f[3]))
        out.append((ln,) + tuple(f[:4]))
    return out


def tokens(text):
    return [(m.start(), m.group()) for m in TOK.finditer(text)]


def code_tokens(toks):
    return [(i, p, s) for i, (p, s) in enumerate(toks) if not s.startswith(('//', '/*'))]


def match_paren(ct, k):
    d = 0
    for m in range(k, len(ct)):
        if ct[m][2] == '(':
            d += 1
        elif ct[m][2] == ')':
            d -= 1
            if d == 0:
                return m
    raise ValueError('unbalanced')


def match_brace(ct, k):
    d = 0
    for m in range(k, len(ct)):
        if ct[m][2] == '{':
            d += 1
        elif ct[m][2] == '}':
            d -= 1
            if d == 0:
                return m
    raise ValueError('unbalanced')


def is_declaration(ct, name_k, close_k):
    """A function's declaration or definition head (not a call): a return type before the name, and each
    parameter at least a type and a name (or empty, or void)."""
    prev = ct[name_k - 1][2] if name_k else ''
    if prev in ('::',):
        prev = ct[name_k - 3][2] if name_k >= 3 else ''
    if not (IDENT.match(prev) and prev not in KEYWORDS) and prev not in ('*', '&'):
        return False
    parts, cur, d = [], [], 0
    for m in range(name_k + 2, close_k):
        s = ct[m][2]
        if s in ('(', '['):
            d += 1
        elif s in (')', ']'):
            d -= 1
        if s == ',' and d == 0:
            parts.append(cur)
            cur = []
        else:
            cur.append(s)
    parts.append(cur)
    if parts == [[]] or parts == [['void']]:
        return True
    return all(len(p) >= 2 and not any(x.startswith(('"', "'", 'S"', 'L"')) or x[0].isdigit() for x in p) for p in parts)


def find_function(texts, scope):
    """Definitions [(file, start, end)] and declarations [(file, start, end)] of a function: offsets of the
    text to rename in (definition: from the name to the closing brace; declaration: the parentheses)."""
    cls, name = scope.split('::')
    defs, decls = [], []
    for fn, text in texts.items():
        toks = tokens(text)
        ct = code_tokens(toks)
        for k, (i, pos, s) in enumerate(ct):
            if s != name or k + 1 >= len(ct) or ct[k + 1][2] != '(':
                continue
            qual = ct[k - 2][2] if k >= 2 and ct[k - 1][2] == '::' else None
            if cls:
                if qual not in (None, cls) or (qual is None and fn != HEADER.get(cls)):
                    continue
            elif qual is not None or fn.endswith('.h') and fn in HEADER.values():
                continue
            close = match_paren(ct, k + 1)
            if not is_declaration(ct, k, close):
                continue
            nxt = close + 1
            while nxt < len(ct) and ct[nxt][2] in ('const',):
                nxt += 1
            if nxt < len(ct) and ct[nxt][2] == '{':
                end = match_brace(ct, nxt)
                defs.append((fn, pos, ct[end][1] + 1))
            elif nxt < len(ct) and ct[nxt][2] == ';':
                decls.append((fn, ct[k + 1][1], ct[close][1] + 1))
    return defs, decls


def rename_span(text, a, b, old, new, member=False):
    """Rename old in text[a:b]: identifier tokens (a member access, x.old or x->old, only if member, else
    only the others) and, in comments, the word. String and character literals are left alone."""
    out, last, n, prev = [], a, 0, ''
    for m in TOK.finditer(text, a, b):
        s = m.group()
        if s.startswith(('//', '/*')):
            if not member:
                rep, k = re.subn(r'\b' + old + r'\b', new, s)
            else:
                rep, k = re.subn(r'(?:(?<=\.)|(?<=->))' + old + r'\b', new, s)
            if k:
                out.append(text[last:m.start()] + rep)
                last = m.end()
            continue
        if s == old and (prev in ('.', '->')) == member:
            out.append(text[last:m.start()] + new)
            last = m.end()
            n += 1
        prev = s
    out.append(text[last:b])
    return text[:a] + ''.join(out) + text[b:], n


def main():
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__)
    dry = '--dry-run' in sys.argv
    entries = load(sys.argv[1])
    files = sorted(f for f in os.listdir(SRC) if f.endswith(('.h', '.cpp')))
    raw = {f: open(SRC + f, 'rb').read().decode('cp1252') for f in files}
    texts = dict(raw)
    errors, done = [], collections.Counter()
    for ln, kind, scope, old, new in entries:
        if kind == 'member':
            errors += rename_member(texts, ln, scope, old, new, done)
            continue
        defs, decls = find_function(texts, scope)
        if len(defs) != 1:
            errors.append('line %d: %s is defined %d times' % (ln, scope, len(defs)))
            continue
        fn, a, b = defs[0]
        used = {s for _, _, s in code_tokens(tokens(texts[fn][a:b]))}
        if new in used:
            errors.append('line %d: %s already uses %s' % (ln, scope, new))
            continue
        texts[fn], n = rename_span(texts[fn], a, b, old, new)
        if not n:
            errors.append('line %d: %s has no %s' % (ln, scope, old))
            continue
        done[kind] += 1
        if kind == 'param':
            # declarations; offsets after the definition moved by the rename
            for dfn, da, db in sorted(find_function(texts, scope)[1], key=lambda x: -x[1]):
                texts[dfn], _ = rename_span(texts[dfn], da, db, old, new)
    if errors:
        sys.exit('\n'.join(errors))
    for f in files:
        if texts[f] != raw[f]:
            out = '\n'.join(realign(a, b) for a, b in zip(raw[f].split('\n'), texts[f].split('\n')))
            print('%s %s' % ('would change' if dry else 'changed', f))
            if not dry:
                open(SRC + f, 'wb').write(out.encode('cp1252'))
    print(', '.join('%d %s' % (v, k) for k, v in sorted(done.items())))


def rename_member(texts, ln, struct, old, new, done):
    errs, found = [], 0
    for fn, text in texts.items():
        for m in re.finditer(r'\bstruct\s+(\w+)\s*(?://[^\n]*\s*)*\{', text):
            d, end = 0, None
            for t in TOK.finditer(text, m.end() - 1):
                if t.group() == '{':
                    d += 1
                elif t.group() == '}':
                    d -= 1
                    if d == 0:
                        end = t.start()
                        break
            body = text[m.end():end]
            has = re.search(r'[\s*]' + old + r'\s*(\[[^\]]*\])?\s*;', body)
            if m.group(1) == struct and has:
                found += 1
                seg = re.sub(r'(?<=[\s*])' + old + r'(?=\s*(\[[^\]]*\])?\s*;)', new, body, count=1)
                texts[fn] = text = text[:m.end()] + seg + text[end:]
            elif has:
                errs.append('line %d: %s is also a member of %s' % (ln, old, m.group(1)))
    if found != 1:
        errs.append('line %d: struct %s with a member %s found %d times' % (ln, struct, old, found))
        return errs
    n = 0
    for fn in texts:
        texts[fn], k = rename_span(texts[fn], 0, len(texts[fn]), old, new, member=True)
        n += k
    done['member'] += 1
    return errs


if __name__ == '__main__':
    os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
    main()
