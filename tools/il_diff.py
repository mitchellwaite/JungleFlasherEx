#!/usr/bin/env python3
"""Instruction-level differences of look-alike Form1 methods, to write one and derive the others.

usage: il_diff.py method_A method_B [method_C ...]   (run from the workbench root)

Prints, for each B, the locals/signature lines and the instructions that differ from A's (compact IL from
show_il.py); "different length" means the shapes differ and B needs reading in full.
"""
import re, subprocess, sys
def ins(m):
    out = subprocess.run([r'work\venv\Scripts\python.exe', 'tools/show_il.py', '--compact', 'ns0.Form1::' + m],
                         capture_output=True, text=True).stdout
    sig = [l for l in out.splitlines() if l.startswith('.method') or l.startswith('.locals')]
    body = re.findall(r'([0-9a-f]{4}) ([a-z0-9.]+)(?: ([^|\n]*))?', out)
    return sig, [(o, n, (a or '').strip()) for o, n, a in body]
sa, a = ins(sys.argv[1])
for m in sys.argv[2:]:
    sb, b = ins(m)
    print('==', m, 'vs', sys.argv[1], 'len', len(b), len(a))
    for x, y in zip(sa, sb):
        if x.replace(sys.argv[1], m) != y: print('  sig:', y)
    if len(a) != len(b):
        print('  different length'); continue
    for x, y in zip(a, b):
        if (x[1], x[2]) != (y[1], y[2]): print('  %s %s %s  (was %s %s)' % (y[0], y[1], y[2], x[1], x[2]))
