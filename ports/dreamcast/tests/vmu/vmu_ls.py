#!/usr/bin/env python3
"""List a raw 128 KiB VMU image (flycast vmu_save_A1.bin): files, sizes, VMS header (descriptions, app id, icon count,
data length, CRC) and, for this port's saves, the SUVM container header (src/vmu/vmu_card.h).
usage: vmu_ls.py IMAGE [--icons]   (--icons: ASCII art of each file's first icon frame)"""
import struct, sys

def main():
    path = sys.argv[1]; img = open(path, 'rb').read()
    if len(img) != 128 * 1024: sys.exit(f'{path}: {len(img)} bytes, not a 128 KiB VMU image')
    B = lambda n: img[n * 512:(n + 1) * 512]
    root = B(255)
    if root[:16] != b'\x55' * 16: print(f'{path}: root block not formatted'); return
    fat_blk, fat_n, dir_blk, dir_n = struct.unpack_from('<HHHH', root, 0x46)
    user = struct.unpack_from('<H', root, 0x50)[0]
    fat = struct.unpack_from('<256H', B(fat_blk))
    free = sum(1 for i in range(user) if fat[i] == 0xFFFC)
    print(f'{path}: user blocks {user}, free {free}, fat @{fat_blk}, dir @{dir_blk}-{dir_blk - dir_n + 1}')
    for d in range(dir_n):
        blk = B(dir_blk - d)
        for e in range(16):
            ent = blk[e * 32:(e + 1) * 32]
            if ent[0] not in (0x33, 0xCC): continue
            first, = struct.unpack_from('<H', ent, 2)
            name = ent[4:16].rstrip(b'\0 ').decode('latin1')
            t = ent[16:24].hex()
            size, hdr = struct.unpack_from('<HH', ent, 24)
            chain = []; b = first
            while b < 256 and len(chain) <= 256: chain.append(b); b = fat[b]
            data = b''.join(B(x) for x in chain)
            h = data[hdr * 512:hdr * 512 + 0x80]
            vd = h[:16].rstrip(b'\0 ').decode('shift_jis', 'replace'); dd = h[16:48].rstrip(b'\0 ').decode('shift_jis', 'replace')
            app = h[48:64].rstrip(b'\0 ').decode('latin1')
            nicon, speed, eye, crc, dlen = struct.unpack_from('<HHHHI', h, 0x40)
            print(f'  {"GAME" if ent[0] == 0xCC else "DATA"} {name:12s} {size:3d} blk ({size * 512} B) chain ok={len(chain) == size} '
                  f'time {t[:4]}-{t[4:6]}-{t[6:8]} {t[8:10]}:{t[10:12]}:{t[12:14]}')
            print(f'       VMS "{vd}" / "{dd}" app "{app}" icons {nicon} speed {speed} eyecatch {eye} crc {crc:04x} data {dlen} B')
            pay = 0x80 + nicon * 512 + [0, 8064, 4544, 2048][eye if eye < 4 else 0]
            p = data[hdr * 512 + pay:hdr * 512 + pay + 16]
            if p[:4] == b'SUVM': print(f'       payload SUVM {p[4:16].hex()}')
            if '--icons' in sys.argv and nicon:
                pal = struct.unpack_from('<16H', data, hdr * 512 + 0x60)
                bm = data[hdr * 512 + 0x80:hdr * 512 + 0x80 + 512]
                for y in range(0, 32, 2):
                    row = ''
                    for x in range(32):
                        v = (bm[(y * 32 + x) // 2] >> (4 if x % 2 == 0 else 0)) & 15
                        a = pal[v] >> 12
                        row += ' ' if a == 0 else '.:-=+*#%@'[min(8, v * 9 // 16)]
                    print('       |' + row + '|')

main()
