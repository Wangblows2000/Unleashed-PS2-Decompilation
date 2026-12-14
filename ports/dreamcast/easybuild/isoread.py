"""Tiny pure-Python ISO9660 reader (no deps). Handles 2048-byte and raw 2352/2336-byte sector images.
Joliet/UDF are ignored: the PS2 primary volume (8.3 names) is what the build needs."""
import os
import struct


class Iso:
    def __init__(self, path):
        self.f = open(path, 'rb')
        self.ss, self.off = self._detect()
        pvd = self._read(16, 1)
        root = pvd[156:190]
        self.root = (struct.unpack('<I', root[2:6])[0], struct.unpack('<I', root[10:14])[0])

    def close(self):
        self.f.close()

    def _detect(self):
        for ss, off in ((2048, 0), (2352, 16), (2352, 24), (2336, 8)):
            self.f.seek(16 * ss + off)
            b = self.f.read(6)
            if b[1:6] == b'CD001' and b[0] == 1:
                return ss, off
        raise ValueError('not an ISO9660 disc image (no CD001 volume descriptor)')

    def _read(self, lba, nsec):
        out = []
        for i in range(nsec):
            self.f.seek((lba + i) * self.ss + self.off)
            out.append(self.f.read(2048))
        return b''.join(out)

    def _dir(self, lba, size):
        data = self._read(lba, (size + 2047) // 2048)[:size]
        p = 0
        while p < len(data):
            n = data[p]
            if n == 0:                       # records never straddle sectors: skip padding
                p = (p // 2048 + 1) * 2048
                continue
            r = data[p:p + n]
            p += n
            nl = r[32]
            name = r[33:33 + nl]
            if name in (b'\x00', b'\x01'):
                continue
            name = name.decode('latin-1').split(';')[0]
            if name.endswith('.') and len(name) > 1:
                name = name[:-1]
            yield name, bool(r[25] & 2), struct.unpack('<I', r[2:6])[0], struct.unpack('<I', r[10:14])[0]

    def walk(self, lba=None, size=None, prefix=''):
        """yield (relpath, is_dir, lba, size), directories before their contents"""
        if lba is None:
            lba, size = self.root
        for name, isdir, l, s in self._dir(lba, size):
            rel = prefix + name
            yield rel, isdir, l, s
            if isdir:
                yield from self.walk(l, s, rel + '/')

    def read_file(self, lba, size, out, chunk=1 << 20):
        """copy one extent to file object out; yields bytes written per chunk"""
        left = size
        pos = lba
        while left > 0:
            n = min(left, chunk)
            if self.ss == 2048:
                self.f.seek(pos * 2048)
                data = self.f.read(n)
            else:
                data = self._read(pos, (n + 2047) // 2048)[:n]
            out.write(data)
            pos += (n + 2047) // 2048
            left -= n
            yield len(data)


def extract(iso_path, dest, progress=None):
    """extract every file of the image into dest. progress(done_bytes, total_bytes, relpath). returns file list"""
    iso = Iso(iso_path)
    try:
        entries = list(iso.walk())
        total = sum(s for _, d, _, s in entries if not d)
        done = 0
        files = []
        for rel, isdir, lba, size in entries:
            path = os.path.join(dest, *rel.split('/'))
            if isdir:
                os.makedirs(path, exist_ok=True)
                continue
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, 'wb') as out:
                for n in iso.read_file(lba, size, out):
                    done += n
                    if progress:
                        progress(done, total, rel)
            files.append(rel)
        return files
    finally:
        iso.close()
