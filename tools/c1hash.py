#!/usr/bin/env python3
"""The VS .NET 2003 front end's identifier hash, and a name's bucket (docs/DECOMPILATION.md, "Names in hash order").

usage: c1hash.py <name>...                  prints each name's bucket (0..1023)
       c1hash.py --tag <name> <lo> <hi>     prints the shortest suffixes _<tag> that put <name>_<tag> in a bucket
                                            from lo to hi (inclusive)

The compiler (c1xx.dll 13.10.3077) interns every identifier with this hash (sub_10425E59): from the seed
0xB170A1BF, h = (h + x) * 1025, then h ^= h >> 6, first for each whole little-endian dword of the name, then for
each remaining byte (sign-extended); then h = h * 0x19660D + 0x3C6EF35F. The name's entry keeps the 16-bit
LOWORD(h) ^ HIWORD(h) (sub_10441716), and a scope's table (1,024 buckets at file scope, mask 1023 at +0x20 of
the scope) puts the name in bucket (that value & mask). It reproduces all 23,136 buckets measured with the pool
method (work/exp/pick.json).
"""
import itertools
import string
import struct
import sys

M = 0xFFFFFFFF


def c1hash(name):
    """The 32-bit hash the front end computes for an identifier."""
    s = name.encode('latin1') if isinstance(name, str) else bytes(name)
    h = 0xB170A1BF
    k = 0
    while len(s) - k >= 4:
        x = ((h + struct.unpack_from('<I', s, k)[0]) * 1025) & M
        h = x ^ (x >> 6)
        k += 4
    for c in s[k:]:
        x = ((h + (c - 256 if c >= 128 else c)) * 1025) & M
        h = x ^ (x >> 6)
    return (h * 0x19660D + 0x3C6EF35F) & M


def bucket(name, mask=1023):
    """The name's bucket in a scope's table: (LOWORD ^ HIWORD of the hash) & mask."""
    h = c1hash(name)
    return ((h ^ (h >> 16)) & 0xFFFF) & mask


def tags(name, lo, hi, count=10):
    """The first suffixes _<tag> (shortest first, then alphabetical) that put name_<tag> in bucket lo..hi."""
    out = []
    for n in itertools.count(1):
        for t in itertools.product(string.ascii_lowercase, repeat=n):
            t = ''.join(t)
            if lo <= bucket('%s_%s' % (name, t)) <= hi:
                out.append(t)
                if len(out) == count:
                    return out


def main():
    a = sys.argv[1:]
    if not a:
        sys.exit(__doc__)
    if a[0] == '--tag':
        name, lo, hi = a[1], int(a[2], 0), int(a[3], 0)
        for t in tags(name, lo, hi):
            print('%s_%s %d' % (name, t, bucket('%s_%s' % (name, t))))
        return
    for name in a:
        print('%s %d' % (name, bucket(name)))


if __name__ == '__main__':
    main()
