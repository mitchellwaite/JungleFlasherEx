#!/usr/bin/env python3
"""Write the inputs the build takes from the release as they are: the signing key's public half, the managed
resources and the Win32 resources.

usage: gen_resources.py <release.exe> <reference.exe> <outdir>

Into <outdir> (work/, git-ignored: all of it is JungleFlasher's data):

* jf.snk: the release's public key blob (160 bytes). AssemblyInfo.cpp delay-signs with ..\\jf.snk, as the
  author's project did, and a public key is all delay signing reads;
* res/<name>: each manifest resource of the reference, under the name the linker gives it (the file name;
  `ns0.` is the obfuscator's namespace, JungleFlasher's is `JungleFlasher`), and res/resources.txt, the
  /ASSEMBLYRESOURCE options in the release's order;
* res/JungleFlasher.res: the release's Win32 resources (the icon, the version information, the manifest)
  as a .res file, in the order of their data in .rsrc, which the linker (cvtres) keeps.
"""
import os
import struct
import sys

import dnfile
import pefile


def manifest_resources(path):
    pe = dnfile.dnPE(path)
    md = pe.net.mdtables
    base = pe.net.struct.ResourcesRva
    out = []
    for row in md.ManifestResource.rows:
        off = row.Offset
        (size,) = struct.unpack('<I', pe.get_data(base + off, 4))
        name = row.Name.value if hasattr(row.Name, 'value') else row.Name
        out.append((name, off, pe.get_data(base + off + 4, size), row.struct.Flags))
    return out


def public_key(path):
    pe = dnfile.dnPE(path)
    pk = pe.net.mdtables.Assembly.rows[0].PublicKey
    return bytes(pk.value if hasattr(pk, 'value') else pk)


def res_entry(typ, name, lang, data, memflags):
    def ident(x):
        if isinstance(x, int):
            return struct.pack('<HH', 0xFFFF, x)
        return (x + '\0').encode('utf-16-le')
    hdr = ident(typ) + ident(name)
    if len(hdr) % 4:
        hdr += bytes(4 - len(hdr) % 4)
    hdr += struct.pack('<IHHII', 0, memflags, lang, 0, 0)
    out = struct.pack('<II', len(data), 8 + len(hdr)) + hdr + data
    if len(out) % 4:
        out += bytes(4 - len(out) % 4)
    return out


def win32_res(path):
    pe = pefile.PE(path)
    entries = []
    for t in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        for n in t.directory.entries:
            for lang in n.directory.entries:
                d = lang.data.struct
                typ = t.id if t.name is None else str(t.name)
                name = n.id if n.name is None else str(n.name)
                entries.append((d.OffsetToData, typ, name, lang.id, pe.get_data(d.OffsetToData, d.Size)))
    entries.sort()
    # rc's memory flags: icons moveable and discardable, the rest moveable and pure (the PE has none of them)
    flags = {3: 0x1010, 14: 0x1030}
    out = struct.pack('<II', 0, 32) + struct.pack('<HHHH', 0xFFFF, 0, 0xFFFF, 0) + bytes(16)  # the empty first entry
    for _, typ, name, lang, data in entries:
        out += res_entry(typ, name, lang, data, flags.get(typ, 0x0030))
    return out, [(typ, name, lang, len(data)) for _, typ, name, lang, data in entries]


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    release, reference, outdir = sys.argv[1:]
    res = os.path.join(outdir, 'res')
    os.makedirs(res, exist_ok=True)
    with open(os.path.join(outdir, 'jf.snk'), 'wb') as f:
        f.write(public_key(release))
    opts = []
    for name, off, data, flags in manifest_resources(reference):
        if name.startswith('ns0.'):
            name = 'JungleFlasher.' + name[4:]
        with open(os.path.join(res, name), 'wb') as f:
            f.write(data)
        opts.append('/ASSEMBLYRESOURCE:..\\res\\%s' % name)
        print('%-40s %8d bytes at %#x, flags %#x' % (name, len(data), off, flags))
    with open(os.path.join(res, 'resources.txt'), 'w', newline='\r\n') as f:
        f.write('\n'.join(opts) + '\n')
    data, listing = win32_res(release)
    with open(os.path.join(res, 'JungleFlasher.res'), 'wb') as f:
        f.write(data)
    for typ, name, lang, size in listing:
        print('Win32 resource type %s, %s, language %#x: %d bytes' % (typ, name, lang, size))


if __name__ == '__main__':
    main()
