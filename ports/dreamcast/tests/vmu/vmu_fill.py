#!/usr/bin/env python3
"""Make a formatted 128 KiB VMU image (flycast vmu_save_A1.bin) with FREE user blocks left: the rest is taken by
dummy data files FILLER01.. (each <= 128 blocks), for the game's "not enough space" path.
usage: vmu_fill.py OUT.bin FREE   (FREE = 200: empty formatted card)"""
import struct, sys

def main():
    out, free = sys.argv[1], int(sys.argv[2])
    img = bytearray(128 * 1024)
    root = bytearray(512); root[:16] = b'\x55' * 16
    root[0x30:0x38] = bytes.fromhex('2026120812000002')   # BCD timestamp
    root[0x10:0x15] = bytes.fromhex('01ffffff64'); root[0x40] = 0xFF   # same root bytes as a flycast-formatted card
    struct.pack_into('<HHHHHHH', root, 0x44, 255, 254, 1, 253, 13, 5, 200)   # root, fat, fat n, dir, dir n, icon, user
    struct.pack_into('<HHH', root, 0x52, 31, 0, 128)   # save area start, -, size (standard values)
    fat = [0xFFFC] * 256
    fat[254] = 0xFFFA; fat[255] = 0xFFFA               # FAT and root: end of chain
    for b in range(253, 240, -1): fat[b] = b - 1 if b > 241 else 0xFFFA   # directory chain 253 -> 241
    used = 200 - free; files = []; nxt = 199          # data files allocate downward from 199, like the BIOS
    k = 0
    while used > 0:
        n = min(128, used); used -= n; k += 1; blocks = list(range(nxt, nxt - n, -1)); nxt -= n
        for i, b in enumerate(blocks): fat[b] = blocks[i + 1] if i + 1 < n else 0xFFFA
        for b in blocks: img[b * 512:(b + 1) * 512] = bytes([k]) * 512
        files.append((f'FILLER{k:02d}', blocks[0], n))
    img[254 * 512:255 * 512] = struct.pack('<256H', *fat)
    img[255 * 512:256 * 512] = root
    d = bytearray(512)
    for i, (name, first, n) in enumerate(files):
        e = bytearray(32); e[0] = 0x33; struct.pack_into('<H', e, 2, first); e[4:16] = name.encode().ljust(12, b' ')
        e[16:24] = bytes.fromhex('2026120812000002'); struct.pack_into('<HH', e, 24, n, 0); d[i * 32:(i + 1) * 32] = e
    img[253 * 512:254 * 512] = d
    open(out, 'wb').write(img)
    print(f'{out}: {len(files)} filler files, {free} free blocks')

main()
