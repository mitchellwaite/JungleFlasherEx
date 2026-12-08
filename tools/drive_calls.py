#!/usr/bin/env python3
"""Lists Form1's methods with their IL size and the drive-layer calls they make, to pick phase B batches.

usage: drive_calls.py work/il/jf.il [--drive] [--written reports/src_match.txt]

For each ns0.Form1 method in jf.il: its approximate IL size, the <Module>::smethod_N it calls from the
drive layer (the ATA layer 0-21, SetupAPI 81-87, device enumeration 118-131, portio 132-158, the AES
142-145) and the DeviceIoControl/CreateFileA/ReadFile/WriteFile/usb_* imports it calls. --drive keeps only
methods with such calls; --written marks (*) the ones the match report lists as MATCH.
"""
import re
import sys

il = open(sys.argv[1], encoding='utf-8-sig').read()
start = il.index('.class public auto ansi ns0.Form1')
end = il.index('} // end of class ns0.Form1', start)
cls = il[start:end]

DRIVE = set(range(0, 22)) | set(range(132, 159)) | set(range(118, 132)) | set(range(81, 88)) | set(range(142, 146))

methods = []
for m in re.finditer(r'\n  \.method (.*?)\n  \} // end of method Form1::(\S+)', cls, re.S):
    body, name = m.group(1), m.group(2)
    offs = re.findall(r'IL_([0-9a-f]{4}):\s+(\S+)', body)
    size = 0
    if offs:
        # size: last instruction offset + its length (approximate with next label or +1..5)
        last_off = int(offs[-1][0], 16)
        size = last_off + 1
    sm = sorted(set(int(x) for x in re.findall(r'call\s+[^\n]*?\bsmethod_(\d+)\(', body)))
    pinv = sorted(set(re.findall(r'call\s+(?:unmanaged \w+ )?[^\n]*?\b(DeviceIoControl|CreateFileA?|ReadFile|WriteFile|usb_\w+)\(', body)))
    f1 = sorted(set(re.findall(r'ns0\.Form1::(method_\d+|\w+_Click|\w+)\(', body)) - {name})
    methods.append((name, size, sm, pinv, f1))

drive_only = '--drive' in sys.argv
written = set()
if '--written' in sys.argv:
    rep = open(sys.argv[sys.argv.index('--written') + 1], encoding='utf-8').read()
    written = set(re.findall(r'MATCH\s+ns0\.Form1::(\S+)', rep))
tot = 0
n = 0
for name, size, sm, pinv, f1 in methods:
    d = [x for x in sm if x in DRIVE]
    if drive_only and not d and not pinv:
        continue
    n += 1
    tot += size
    print('%-40s %6d %s sm=%s pinv=%s' % (name, size, '*' if name in written else ' ', d, pinv))
print('methods: %d  ~IL bytes: %d' % (n, tot))
