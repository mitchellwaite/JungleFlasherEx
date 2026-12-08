#!/usr/bin/env python3
"""Print methods of the reference as ildasm shows them, for writing their MC++.

usage: show_il.py [--il work\\il\\jf.il] [--short | --compact] <name> [<name> ...]

<name> is a method's name (method_361), or Type::name (ns0.Form1::method_361, <Module>::smethod_30) when
several types have one by that name. --short drops the noise from signatures (the CallConvCdecl and
sign/const modifiers, the framework assembly prefixes). The listing is ildasm's, from build.ps1's
work\\il\\jf.il.
"""
import argparse
import collections
import re

SKIP = {'modopt', 'modreq', 'pinvokeimpl', 'marshal', 'int32', 'int8'}


def method_name(header):
    for m in re.finditer(r'([^\s(\[\]]+)\(', header):
        if m.group(1) not in SKIP:
            return m.group(1)
    return '?'


def methods(path):
    lines = open(path, encoding='utf-8-sig').read().splitlines()
    out = collections.OrderedDict()
    classes = []
    i = 0
    while i < len(lines):
        line = lines[i]
        s = line.lstrip()
        if s.startswith('.class '):
            classes.append(s.split()[-1])
        elif re.match(r'^\s*\} // end of class ', line) and classes:
            classes.pop()
        elif s.startswith('.method '):
            indent = len(line) - len(s)
            j = i + 1
            while not (lines[j].startswith(' ' * indent + '}') and len(lines[j]) - len(lines[j].lstrip()) == indent):
                j += 1
            body = lines[i:j + 1]
            brace = next(k for k, l in enumerate(body) if l.strip() == '{')
            header = ' '.join(l.strip() for l in body[:brace])
            key = '::'.join((classes or ['<Module>']) + [method_name(header)])
            k, n = key, 1
            while k in out:
                n += 1
                k = '%s#%d' % (key, n)
            out[k] = '\n'.join(l.rstrip() for l in body)
            i = j
        i += 1
    return out


def shorten(text):
    text = re.sub(r'modopt\(\[[^\]]*\][\w.]*\)', '', text)
    text = re.sub(r'\[(mscorlib|System|System\.Windows\.Forms|System\.Drawing)\]System\.', '', text)
    text = re.sub(r'  +', ' ', text)
    return text


def compact(text, width=118):
    """The method in few lines: its signature on one line, the locals, then the instructions packed several
    to a line (`IL_0012 ldc.i4.s 13`, separated by `|`), with call signatures reduced to the callee's name."""
    text = shorten(text)
    lines = [l.strip() for l in text.splitlines()]
    # Join an instruction's continuation lines (multi-line call signatures, switch tables) to it.
    joined = []
    for l in lines:
        if not l or l.startswith('//') or l in ('{', '}') or l.startswith(('.maxstack', '.vtentry', '} // end')):
            continue
        if joined and not re.match(r'^(IL_[0-9a-f]+:|\.|\}|\{|catch|finally|fault|filter)', l):
            joined[-1] += ' ' + l
        else:
            joined.append(l)
    out, row = [], ''
    for l in joined:
        if not l.startswith('IL_'):
            if row:
                out.append(row)
                row = ''
            out.append(re.sub(r'\s+', ' ', l))
            continue
        l = re.sub(r'^IL_([0-9a-f]+):\s*', r'\1 ', l)
        l = re.sub(r'(call|callvirt|newobj|ldftn)\s+(instance\s+)?\S+(\s+\*)?\s+([^\s(]+)\(.*\)$', r'\1 \4', l)
        l = re.sub(r'\s+', ' ', l)
        if row and len(row) + len(l) + 3 > width:
            out.append(row)
            row = ''
        row = l if not row else row + ' | ' + l
    if row:
        out.append(row)
    return '\n'.join(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--il', default=r'work\il\jf.il')
    ap.add_argument('--short', action='store_true')
    ap.add_argument('--compact', action='store_true',
                    help='--short, packed several instructions to a line, call signatures dropped')
    ap.add_argument('names', nargs='+')
    a = ap.parse_args()
    ms = methods(a.il)
    for want in a.names:
        hits = [k for k in ms if k == want or k.split('::')[-1].split('#')[0] == want or k.split('#')[0] == want]
        if not hits:
            print('===== %s: not found' % want)
        for k in hits:
            print('=====', k)
            print(compact(ms[k]) if a.compact else shorten(ms[k]) if a.short else ms[k])


if __name__ == '__main__':
    main()
