"""Compare the methods of two ildasm listings.

ildasm prints symbolic names, so metadata-token renumbering doesn't show up as a difference;
the IL offsets (IL_xxxx) only line up if the bodies have the same size. Comments and blank
lines are ignored.

Usage: il_compare.py <original.il> <rebuilt.il> [N]   (N: print unified diffs of the first N differences)
Output lines (parsed by build.ps1):
  identical: <n>  different: <n>  native->pinvoke: <n>  only in A: <n>  only in B: <n>
  different: name, name, ...
"""
import collections
import difflib
import re
import sys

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
            norm = [re.sub(r'\s*//.*$', '', l).rstrip() for l in body]
            norm = [l for l in norm if l.strip()]
            key = '::'.join(classes + [method_name(header)])
            k, n = key, 1
            while k in out:
                n += 1
                k = '%s#%d' % (key, n)
            out[k] = '\n'.join(norm)
            i = j
        i += 1
    return out


a, b = methods(sys.argv[1]), methods(sys.argv[2])
same, diff, pinv = [], [], []
for k in a:
    if k not in b:
        continue
    if a[k] == b[k]:
        same.append(k)
    elif 'pinvokeimpl(/* No map */)' in a[k] and re.search(r'pinvokeimpl\("[^"]+"', b[k]):
        pinv.append(k)
    else:
        diff.append(k)
only_a = [k for k in a if k not in b]
only_b = [k for k in b if k not in a]
print('methods in A: %d, in B: %d' % (len(a), len(b)))
print('identical: %d  different: %d  native->pinvoke: %d  only in A: %d  only in B: %d' % (
    len(same), len(diff), len(pinv), len(only_a), len(only_b)))
print('different: ' + ', '.join(diff))
print('native->pinvoke: ' + ', '.join(pinv))
if only_a:
    print('only in A: ' + ', '.join(only_a))
if only_b:
    print('only in B: ' + ', '.join(only_b))
if len(sys.argv) > 3:
    for k in diff[:int(sys.argv[3])]:
        print('\n=== ' + k)
        print('\n'.join(list(difflib.unified_diff(a[k].splitlines(), b[k].splitlines(), lineterm='', n=1))[:40]))
