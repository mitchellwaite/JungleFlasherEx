"""Summarise a mixed-mode (.NET + native) PE such as JungleFlasher.exe.

Prints the PE/CLR headers, the Rich header (which compiler/linker built it), the metadata
table sizes, where the IL lives, and what the native methods called from managed code are.

Usage: inspect_pe.py <exe> [<exe> ...]
"""
import collections
import logging
import struct
import sys

import dnfile

# dnfile logs a warning per unreadable string; the obfuscated original has deliberately corrupt metadata
logging.disable(logging.WARNING)

# Rich header product ids seen in VS .NET 2003 output (subset)
PRODID = {1: 'Import0', 4: 'Linker600', 15: 'Masm710', 90: 'Linker710', 93: 'Implib710',
          94: 'Cvtres710', 95: 'Utc1310_C', 96: 'Utc1310_CPP'}


def section_of(pe, rva):
    for s in pe.sections:
        if s.VirtualAddress <= rva < s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData):
            return s
    return None


def main(path):
    print('=' * 78)
    print(path)
    dn = dnfile.dnPE(path)
    fh, oh = dn.FILE_HEADER, dn.OPTIONAL_HEADER
    print('Machine %#x  Subsystem %d  TimeDateStamp %#x  Linker %d.%d  ImageBase %#x' % (
        fh.Machine, oh.Subsystem, fh.TimeDateStamp, oh.MajorLinkerVersion, oh.MinorLinkerVersion, oh.ImageBase))
    for s in dn.sections:
        print('  section %-8s rva %#08x vsize %#08x raw %#08x' % (
            s.Name.rstrip(b'\0').decode(errors='replace'), s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData))
    for imp in getattr(dn, 'DIRECTORY_ENTRY_IMPORT', []):
        print('  import %-14s %3d functions' % (imp.dll.decode(), len(imp.imports)))
    rich = dn.parse_rich_header()
    if rich:
        v = rich['values']
        print('  Rich header (prodid/build x count):')
        for k in range(0, len(v), 2):
            pid, build = v[k] >> 16, v[k] & 0xffff
            print('    %-12s build %5d  x%d' % (PRODID.get(pid, 'prodid %d' % pid), build, v[k + 1]))

    cor = dn.net
    f = cor.struct.Flags
    print('  CLR header %d.%d  flags %#x  ILONLY=%s 32BITREQUIRED=%s STRONGNAMESIGNED=%s' % (
        cor.struct.MajorRuntimeVersion, cor.struct.MinorRuntimeVersion, f, bool(f & 1), bool(f & 2), bool(f & 8)))
    print('  metadata version %s' % cor.metadata.struct.Version.rstrip(b'\0').decode())
    print('  VTableFixups rva %#x size %#x (%d entries)' % (
        cor.struct.VTableFixupsRva, cor.struct.VTableFixupsSize, cor.struct.VTableFixupsSize // 8))
    sn = dn.get_data(cor.struct.StrongNameSignatureRva, cor.struct.StrongNameSignatureSize)
    print('  strong-name signature: %s' % ('all zero (invalid)' if sn == bytes(len(sn)) else 'present'))
    mdt = cor.mdtables
    print('  tables: ' + ', '.join('%s=%d' % (t.name, t.num_rows) for t in mdt.tables_list if t.num_rows))
    for r in mdt.AssemblyRef.rows:
        print('  assemblyref %s %d.%d.%d.%d' % (r.Name, r.MajorVersion, r.MinorVersion, r.BuildNumber, r.RevisionNumber))
    ns = collections.Counter(str(t.TypeNamespace) for t in mdt.TypeDef.rows)
    print('  namespaces: %s' % dict(ns))

    tok = cor.struct.EntryPointTokenOrRva & 0xffffff
    ep = mdt.MethodDef.rows[tok - 1]
    print('  entry point token %#x: %s (%s)' % (cor.struct.EntryPointTokenOrRva, ep.Name,
                                                 'native' if ep.ImplFlags.miNative else 'IL'))

    il_bytes, il_by_section, natives = 0, collections.Counter(), collections.Counter()
    in_image = []
    for m in mdt.MethodDef.rows:
        if not m.Rva:
            continue
        if m.ImplFlags.miNative:
            b = dn.get_data(m.Rva, 2)
            if b == b'\xff\x25':
                natives['import thunk (jmp [IAT])'] += 1
            else:
                natives['native code in image'] += 1
                in_image.append(str(m.Name))
            continue
        sec = section_of(dn, m.Rva)
        if sec is None:
            il_by_section['outside image (corrupt)'] += 1
            continue
        h = dn.get_data(m.Rva, 12)
        if h[0] & 3 == 2:
            size = 1 + (h[0] >> 2)
        else:
            size = (struct.unpack('<H', h[:2])[0] >> 12) * 4 + struct.unpack('<I', h[4:8])[0]
        il_bytes += size
        il_by_section['%s@%#x' % (sec.Name.rstrip(b'\0').decode(), sec.VirtualAddress)] += 1
    print('  IL method bodies: %d (%.0f KB) by section %s' % (sum(il_by_section.values()), il_bytes / 1024, dict(il_by_section)))
    print('  native methods: %s' % dict(natives))
    print('  native code in image: %s' % ', '.join(sorted(in_image)))
    fr = collections.Counter()
    for r in (mdt.FieldRva.rows if mdt.FieldRva else []):
        s = section_of(dn, r.Rva)
        fr[s.Name.rstrip(b'\0').decode() if s else 'outside image (corrupt)'] += 1
    print('  FieldRVA (native globals visible to IL): %s' % dict(fr))
    relocs = sum(len(b.entries) for b in getattr(dn, 'DIRECTORY_ENTRY_BASERELOC', []))
    print('  base relocations: %d' % relocs)


if __name__ == '__main__':
    for p in sys.argv[1:]:
        main(p)
