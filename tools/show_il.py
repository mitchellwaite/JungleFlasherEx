#!/usr/bin/env python3
"""Print methods of the reference as ildasm shows them, for writing their MC++.

usage: show_il.py [--il work\\il\\jf.il] [--short] <name> [<name> ...]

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


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--il', default=r'work\il\jf.il')
    ap.add_argument('--short', action='store_true')
    ap.add_argument('names', nargs='+')
    a = ap.parse_args()
    ms = methods(a.il)
    for want in a.names:
        hits = [k for k in ms if k == want or k.split('::')[-1].split('#')[0] == want or k.split('#')[0] == want]
        if not hits:
            print('===== %s: not found' % want)
        for k in hits:
            print('=====', k)
            print(shorten(ms[k]) if a.short else ms[k])


if __name__ == '__main__':
    main()
