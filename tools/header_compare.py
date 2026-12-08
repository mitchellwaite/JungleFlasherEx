#!/usr/bin/env python3
"""Compare the method headers and exception sections of the reference and its ilasm rebuild.

usage: header_compare.py <reference.exe> <rebuilt.exe> <report.txt>

il_compare.py compares ildasm listings, which don't show everything in a method's header: ildasm
prints `init` only with `.locals`, and nothing of a tiny/fat choice or of the class-token field of a
finally/fault clause. This pairs the IL bodies by owner and name and compares those directly.

ilasm can't reproduce three things the compiler wrote, and none of them changes behaviour:
  * the init-locals flag on a method without locals (it only matters for localloc, so that is checked);
  * a fat header where a tiny one fits (max stack 8, no locals, no exception clauses, < 64 bytes);
  * the class-token field of a finally/fault clause. The CLR ignores it for those clauses. VS .NET 2003
    leaves a stale token from the object file there; ilasm writes 0 or, in some bodies, leaves it
    uninitialized (so ilasm's output isn't byte-for-byte deterministic).
Anything else (max stack, code size, clauses, a locals signature) is a failure: exit code 1.
"""
import collections
import logging
import os
import sys

logging.disable(logging.WARNING)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cil  # noqa: E402
import verify_reference as vr  # noqa: E402


def bodies(img):
    out, seen = {}, collections.Counter()
    for rid, m in enumerate(img.rows('MethodDef'), 1):
        if not m.Rva or m.ImplFlags.miNative:
            continue
        k = img.name('MethodDef', rid)
        seen[k] += 1
        out['%s#%d' % (k, seen[k])] = img.body(rid)
    return out


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    ref, reb = vr.Image(sys.argv[1], 'a'), vr.Image(sys.argv[2], 'b')
    ba, bb = bodies(ref), bodies(reb)
    kinds, examples, problems = collections.Counter(), collections.defaultdict(list), []
    for k, x in ba.items():
        y = bb.get(k)
        if y is None:
            continue  # a native method in the rebuild's input that the rewrite replaced; il_compare covers those
        found, bad = [], []
        localloc = any(i[1] == 'localloc' for i in cil.decode(x.code))
        if x.maxstack != y.maxstack:
            bad.append('max stack %d -> %d' % (x.maxstack, y.maxstack))
        if len(x.code) != len(y.code):
            bad.append('code size %d -> %d' % (len(x.code), len(y.code)))
        if bool(x.locsig) != bool(y.locsig):
            bad.append('locals signature %s -> %s' % (bool(x.locsig), bool(y.locsig)))
        if [e[:5] for e in x.eh] != [e[:5] for e in y.eh]:
            bad.append('exception clauses differ')
        if x.fat != y.fat:
            if x.fat and not x.locsig and not x.eh and x.maxstack == 8 and len(x.code) < 64:
                found.append('fat header -> tiny (max stack 8, no locals)')
            else:
                bad.append('fat %s -> %s' % (x.fat, y.fat))
        # a tiny header reads as init (dnlib's convention); compare the flag only between fat headers
        if x.fat and y.fat and x.init != y.init or x.fat and not y.fat and not x.init:
            if not x.locsig and not localloc:
                found.append('init locals dropped (no locals, no localloc)')
            else:
                bad.append('init locals %s -> %s' % (x.init, y.init))
        fa = [e[5] for e in x.eh if e[0] in (2, 4)]
        fb = [e[5] for e in y.eh if e[0] in (2, 4)]
        if fa != fb:
            found.append('finally/fault class field differs' + (' (zeroed)' if all(v == 0 for v in fb) else
                                                                 ' (ilasm left it uninitialized)'))
        key = '; '.join(found) or 'identical header and exception section'
        kinds[key] += 1
        if len(examples[key]) < 4:
            examples[key].append(k)
        if bad:
            problems.append('%s: %s' % (k, '; '.join(bad)))
    lines = ['Reference: %s' % sys.argv[1], 'Rebuild:   %s' % sys.argv[2], '',
             'IL bodies compared: %d' % sum(kinds.values())]
    for k, n in kinds.most_common():
        lines.append('  %4d  %s  (e.g. %s)' % (n, k, ', '.join(examples[k])))
    lines.append('Problems: %d' % len(problems))
    lines += ['  ' + p for p in problems]
    text = '\n'.join(lines) + '\n'
    with open(sys.argv[3], 'w', encoding='utf-8') as f:
        f.write(text)
    print(text)
    sys.exit(1 if problems else 0)


if __name__ == '__main__':
    main()
