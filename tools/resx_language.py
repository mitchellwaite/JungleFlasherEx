"""Write a form's $this.Language into its .resx as the release's serialized bytes.

    resx_language.py <JungleFlasher.<form>.resources> <form>.resx

resgen writes a .resx's CultureInfo entries as text ("Invariant Language (Invariant Country)"), and compiling
that text gives a CultureInfo whose caches are empty: 376 bytes serialized. The release's $this.Language
(every form's) is the same CultureInfo serialized with its compare, text and number info filled in, 1447 bytes:
the author's IDE compiled the .resx in its own process, where those caches had been used. Neither resgen nor
the IDE run from the command line (devenv /build) fills them, so src\\gen_resx.cmd writes the entry as the
release's bytes (application/x-microsoft.net.object.binary.base64), which compile back to the same bytes.
The designer writes it as text again when it saves the form (docs/DECOMPILATION.md, phase E).

Runs in the XP VM (Python 3.4, from src\\gen_resx.cmd) and on the host.
"""
import base64
import re
import struct
import sys


def read7(b, p):
    v = s = 0
    while True:
        c = b[p]
        p += 1
        v |= (c & 0x7F) << s
        s += 7
        if not c & 0x80:
            return v, p


def resources(path):
    """{name: (type name, serialized value)} of a .NET 1.x .resources file."""
    b = open(path, 'rb').read()
    magic, = struct.unpack_from('<I', b, 0)
    if magic != 0xBEEFCACE:
        raise SystemExit('%s: not a .resources file' % path)
    p = 12
    for _ in range(2):  # reader and resource set type names
        n, p = read7(b, p)
        p += n
    ver, count, ntypes = struct.unpack_from('<iii', b, p)
    p += 12
    types = []
    for _ in range(ntypes):
        n, p = read7(b, p)
        types.append(b[p:p + n].decode('utf-8'))
        p += n
    while p % 8:
        p += 1
    p += 4 * count  # name hashes
    positions = struct.unpack_from('<%di' % count, b, p)
    p += 4 * count
    data, = struct.unpack_from('<i', b, p)
    names = p + 4
    entries = []
    for pos in positions:
        q = names + pos
        n, q = read7(b, q)
        name = b[q:q + n].decode('utf-16-le')
        off, = struct.unpack_from('<i', b, q + n)
        entries.append((off, name))
    entries.sort()
    out = {}
    for k, (off, name) in enumerate(entries):
        end = entries[k + 1][0] if k + 1 < len(entries) else len(b) - data
        v = b[data + off:data + end]
        t, q = read7(v, 0)
        out[name] = (types[t], v[q:])
    return out


def main():
    res, resx = sys.argv[1], sys.argv[2]
    typ, value = resources(res)['$this.Language']
    if not typ.startswith('System.Globalization.CultureInfo,'):
        raise SystemExit('%s: $this.Language is a %s' % (res, typ))
    text = open(resx, 'rb').read().decode('utf-8')
    b64 = base64.b64encode(value).decode('ascii')
    lines = '\n'.join('        ' + b64[i:i + 80] for i in range(0, len(b64), 80))
    entry = ('<data name="$this.Language" mimetype="application/x-microsoft.net.object.binary.base64">\n'
             '    <value>\n%s\n</value>\n  </data>' % lines)
    new, n = re.subn(r'<data name="\$this\.Language"[^>]*>.*?</data>', lambda m: entry, text, flags=re.S)
    if n != 1:
        raise SystemExit('%s: %d $this.Language entries' % (resx, n))
    if '\r\n' in text:
        new = new.replace('\r\n', '\n').replace('\n', '\r\n')
    open(resx, 'wb').write(new.encode('utf-8'))


if __name__ == '__main__':
    main()
