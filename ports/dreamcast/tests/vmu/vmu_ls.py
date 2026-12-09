#!/usr/bin/env python3
"""List a raw 128 KiB VMU image (flycast vmu_save_A1.bin): files, sizes, VMS header (descriptions, app id, icon count,
data length, CRC checked) and, for this port's saves, the SUVM container header (src/vmu/vmu_card.h).
usage: vmu_ls.py IMAGE [--icons] [--icon-png DIR]
  --icons          ASCII art of each file's first icon frame
  --icon-png DIR   every icon frame as DIR/<file>_<frame>.png (x8, RGBA from the ARGB4444 palette)
Importable: parse(img) -> (summary dict, [file dicts with 'icons': list of 32x32 RGBA rows]) (tests/vmu/check_icon.py)."""
import os, struct, sys


def crc16(b, crc=0):   # CRC-16/XMODEM (poly 0x1021, init 0): the VMS header CRC, src/vmu/vmu_util.c vmu_crc16
    for x in b:
        crc ^= x << 8
        for _ in range(8): crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc


def argb(v):
    return (((v >> 8) & 15) * 17, ((v >> 4) & 15) * 17, (v & 15) * 17, (v >> 12) * 17)


def parse(img):
    B = lambda n: img[n * 512:(n + 1) * 512]
    root = B(255)
    if root[:16] != b'\x55' * 16: return None, []
    fat_blk, fat_n, dir_blk, dir_n = struct.unpack_from('<HHHH', root, 0x46)
    user = struct.unpack_from('<H', root, 0x50)[0]
    fat = struct.unpack_from('<256H', B(fat_blk))
    free = sum(1 for i in range(user) if fat[i] == 0xFFFC)
    files = []
    for d in range(dir_n):
        blk = B(dir_blk - d)
        for e in range(16):
            ent = blk[e * 32:(e + 1) * 32]
            if ent[0] not in (0x33, 0xCC): continue
            first, = struct.unpack_from('<H', ent, 2)
            size, hdr = struct.unpack_from('<HH', ent, 24)
            chain = []; b = first
            while b < 256 and len(chain) <= 256: chain.append(b); b = fat[b]
            data = b''.join(B(x) for x in chain)
            h0 = hdr * 512; h = data[h0:h0 + 0x80]
            nicon, speed, eye, crc, dlen = struct.unpack_from('<HHHHI', h, 0x40)
            eyesz = [0, 8064, 4544, 2048][eye if eye < 4 else 0]
            pay = 0x80 + nicon * 512 + eyesz
            f = dict(game=ent[0] == 0xCC, name=ent[4:16].rstrip(b'\0 ').decode('latin1'), time=ent[16:24].hex(),
                     size=size, chain_ok=len(chain) == size, vd=h[:16].rstrip(b'\0 ').decode('shift_jis', 'replace'),
                     dd=h[16:48].rstrip(b'\0 ').decode('shift_jis', 'replace'),
                     app=h[48:64].rstrip(b'\0 ').decode('latin1'), nicon=nicon, speed=speed, eye=eye, crc=crc,
                     dlen=dlen, payload=data[h0 + pay:h0 + pay + 16], icons=[], pal=[])
            if not f['game'] and h0 + pay + dlen <= len(data):
                z = bytearray(data[h0:h0 + pay + dlen]); z[0x46:0x48] = b'\0\0'
                f['crc_ok'] = crc16(z) == crc
            else:
                f['crc_ok'] = None   # GAME files: the BIOS does not check a header CRC
            if 0 < nicon <= 3:
                pal = struct.unpack_from('<16H', data, h0 + 0x60); f['pal'] = list(pal)
                for k in range(nicon):
                    bm = data[h0 + 0x80 + 512 * k:h0 + 0x80 + 512 * (k + 1)]
                    f['icons'].append([[argb(pal[(bm[(y * 32 + x) // 2] >> (4 if x % 2 == 0 else 0)) & 15])
                                        for x in range(32)] for y in range(32)])
            files.append(f)
    return dict(user=user, free=free, fat=fat_blk, dir=dir_blk, dir_n=dir_n), files


def main():
    path = sys.argv[1]; img = open(path, 'rb').read()
    if len(img) != 128 * 1024: sys.exit(f'{path}: {len(img)} bytes, not a 128 KiB VMU image')
    s, files = parse(img)
    if s is None: print(f'{path}: root block not formatted'); return
    print(f'{path}: user blocks {s["user"]}, free {s["free"]}, fat @{s["fat"]}, dir @{s["dir"]}-{s["dir"] - s["dir_n"] + 1}')
    png = sys.argv[sys.argv.index('--icon-png') + 1] if '--icon-png' in sys.argv else None
    for f in files:
        t = f['time']
        print(f'  {"GAME" if f["game"] else "DATA"} {f["name"]:12s} {f["size"]:3d} blk ({f["size"] * 512} B) chain ok={f["chain_ok"]} '
              f'time {t[:4]}-{t[4:6]}-{t[6:8]} {t[8:10]}:{t[10:12]}:{t[12:14]}')
        ck = '' if f['crc_ok'] is None else (' ok' if f['crc_ok'] else ' BAD')
        print(f'       VMS "{f["vd"]}" / "{f["dd"]}" app "{f["app"]}" icons {f["nicon"]} speed {f["speed"]} '
              f'eyecatch {f["eye"]} crc {f["crc"]:04x}{ck} data {f["dlen"]} B')
        if f['payload'][:4] == b'SUVM': print(f'       payload SUVM {f["payload"][4:16].hex()}')
        if '--icons' in sys.argv and f['icons']:
            for y in range(0, 32, 2):
                row = ''
                for x in range(32):
                    r, g, b, a = f['icons'][0][y][x]
                    row += ' ' if a == 0 else '.:-=+*#%@'[min(8, (r * 299 + g * 587 + b * 114) // 1000 * 9 // 256)]
                print('       |' + row + '|')
        if png and f['icons']:
            from PIL import Image
            os.makedirs(png, exist_ok=True)
            for k, ic in enumerate(f['icons']):
                im = Image.new('RGBA', (32, 32)); im.putdata([tuple(p) for row in ic for p in row])
                im.resize((256, 256), Image.NEAREST).save(os.path.join(png, f'{f["name"]}_{k}.png'))


if __name__ == '__main__':
    main()
