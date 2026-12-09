#!/usr/bin/env python3
"""Read the metadata of a VS .NET 2003 /clr object file (its .cormeta section) with dnfile.

usage: objmeta.py <file.obj> [table ...]   prints the obj's TypeDef and MethodDef rows (or the tables named)
"""
import logging
import struct
import sys

logging.disable(logging.WARNING)
import dnfile  # noqa: E402


class _FakePE:
    """Just enough of a dnfile PE for ClrMetaData: the section's bytes, addressed from 0."""
    def __init__(self, data):
        self.data = data
        self.__data__ = data

    def get_data(self, rva, size):
        return self.data[rva:rva + size]

    def get_offset_from_rva(self, rva):
        return rva

    def get_string_at_rva(self, rva, max_length=1 << 20):
        end = self.data.index(bytes(1), rva)
        return self.data[rva:end]

    def add_warning(self, msg):
        pass


def cormeta(path):
    data = open(path, 'rb').read()
    machine, nsec = struct.unpack_from('<HH', data, 0)
    opt = struct.unpack_from('<H', data, 16)[0]
    for k in range(nsec):
        p = 20 + opt + 40 * k
        name = data[p:p + 8].rstrip(b'\0')
        size, ptr = struct.unpack_from('<II', data, p + 16)
        if name == b'.cormeta':
            return data[ptr:ptr + size]
    return None


class ObjMeta:
    def __init__(self, path):
        raw = cormeta(path)
        if raw is None:
            raise ValueError('%s has no .cormeta section' % path)
        self.md = dnfile.ClrMetaData(_FakePE(raw), 0, len(raw))
        self.md.parse() if hasattr(self.md, 'parse') else None
        self.tables = None
        for s in self.md.streams_list:
            if isinstance(s, dnfile.stream.MetaDataTables):
                self.tables = s
        self.t = {t.name: t for t in self.tables.tables_list}

    def rows(self, name):
        t = self.t.get(name)
        return t.rows if t else []


if __name__ == '__main__':
    m = ObjMeta(sys.argv[1])
    for t in m.tables.tables_list:
        print('%-20s %d' % (t.name, len(t.rows)))
