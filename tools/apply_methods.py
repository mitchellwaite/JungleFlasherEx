#!/usr/bin/env python3
"""Replaces a form's stubs with written methods, in place (so the declaration order stays the reference's).

usage: apply_methods.py [--replace] [--bodies] <batch.txt> [src/JungleFlasher/Form1.h]

The batch file has blocks `@@ method_N`, each followed by the method's full text as it goes in the class
body (one tab of indent). Each stub is the one line `	<access>: ... method_N(...) { PilotStub(); ... }`.
With --bodies, a block holds only the statements of the body (two tabs of indent; an empty block is an
empty body): the signature is the stub's, so the parameter names are the stub's too (`sender`, `e`,
`pByte_0`...). With --replace, a block may also replace a method that is already written: the one whose
`	<access>: ... method_N(` line opens it, through its closing `	}` line (for rewriting a method after a
failed match; with --bodies the signature is then that method's). The header keeps its line endings and
code page (cp1252). Keep batch files out of the repository (under work/ or a scratch folder): they are
only a means of editing the header.
"""
import io
import re
import sys

args = sys.argv[1:]
replace = '--replace' in args
bodies = '--bodies' in args
args = [a for a in args if a not in ('--replace', '--bodies')]
batch_path = args[0]
hdr = args[1] if len(args) > 1 else 'src/JungleFlasher/Form1.h'
text = io.open(batch_path, encoding='utf-8').read().replace('\r\n', '\n')
blocks = re.split(r'^@@ (\S+)\n', text, flags=re.M)
assert blocks[0].strip() == ''
items = list(zip(blocks[1::2], blocks[2::2]))

src = io.open(hdr, encoding='cp1252', newline='').read()
nl = '\r\n' if '\r\n' in src else '\n'
lines = src.split(nl)
done = []
for name, body in items:
    access = r'^\t(?:private|public|protected): .*\b' + re.escape(name) + r'\('
    stub = re.compile(access + r'.*PilotStub\(\);.*\}\s*$')
    hits = [k for k, l in enumerate(lines) if stub.match(l)]
    if hits or not replace:
        assert len(hits) == 1, (name, hits)
        start = end = hits[0]
        sig = lines[start][:lines[start].index(' { PilotStub();')]
    else:
        opener = re.compile(access)
        hits = [k for k, l in enumerate(lines) if opener.match(l)]
        assert len(hits) == 1, (name, hits)
        start = hits[0]
        end = next(k for k in range(start + 1, len(lines)) if lines[k] == '\t}')
        sig = lines[start]
    if bodies:
        stmts = body.strip('\n')
        new = [sig, '\t{'] + (stmts.split('\n') if stmts.strip() else []) + ['\t}']
    else:
        new = body.rstrip('\n').split('\n')
    lines[start:end + 1] = new
    done.append(name)
io.open(hdr, 'w', encoding='cp1252', newline='').write(nl.join(lines))
print('replaced', len(done), ':', ' '.join(done))
