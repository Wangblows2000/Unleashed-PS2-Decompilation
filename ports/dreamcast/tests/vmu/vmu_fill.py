#!/usr/bin/env python3
"""Make a formatted 128 KiB VMU image (flycast vmu_save_A1.bin) with FREE user blocks left: the rest is taken by
dummy data files FILLER01.. (each <= 128 blocks), for the game's "not enough space" path.
usage: vmu_fill.py OUT.bin FREE [--copy SRC.bin NAME]   (FREE = 200: empty formatted card)
  --copy: also store file NAME of the VMU image SRC.bin (e.g. the game's SONICULSYS_A), byte for byte, in the blocks
          below the fillers; FREE stays the free count of the result (a card holding system data only)"""
import struct, sys

def read_file(src, name):
    img = open(src, 'rb').read(); B = lambda n: img[n * 512:(n + 1) * 512]
    fat_blk, _, dir_blk, dir_n = struct.unpack_from('<HHHH', B(255), 0x46)
    fat = struct.unpack_from('<256H', B(fat_blk))
    for d in range(dir_n):
        for e in range(16):
            ent = B(dir_blk - d)[e * 32:(e + 1) * 32]
            if ent[0] in (0x33, 0xCC) and ent[4:16].rstrip(b'\0 ').decode('latin1') == name:
                chain, b = [], struct.unpack_from('<H', ent, 2)[0]
                while b < 256: chain.append(b); b = fat[b]
                assert len(chain) == struct.unpack_from('<H', ent, 24)[0], name + ': chain length != size'
                return bytearray(ent), [B(x) for x in chain]
    sys.exit(f'{src}: no file {name}')

def main():
    a = sys.argv[1:]
    copy = None
    if '--copy' in a: i = a.index('--copy'); copy = read_file(a[i + 1], a[i + 2]); del a[i:i + 3]
    out, free = a[0], int(a[1])
    img = bytearray(128 * 1024)
    root = bytearray(512); root[:16] = b'\x55' * 16
    root[0x30:0x38] = bytes.fromhex('2026120812000002')   # BCD timestamp
    root[0x10:0x15] = bytes.fromhex('01ffffff64'); root[0x40] = 0xFF   # same root bytes as a flycast-formatted card
    struct.pack_into('<HHHHHHH', root, 0x44, 255, 254, 1, 253, 13, 5, 200)   # root, fat, fat n, dir, dir n, icon, user
    struct.pack_into('<HHH', root, 0x52, 31, 0, 128)   # save area start, -, size (standard values)
    fat = [0xFFFC] * 256
    fat[254] = 0xFFFA; fat[255] = 0xFFFA               # FAT and root: end of chain
    for b in range(253, 240, -1): fat[b] = b - 1 if b > 241 else 0xFFFA   # directory chain 253 -> 241
    used = 200 - free - (len(copy[1]) if copy else 0); files = []; nxt = 199   # data files allocate downward from 199, like the BIOS
    k = 0
    while used > 0:
        n = min(128, used); used -= n; k += 1; blocks = list(range(nxt, nxt - n, -1)); nxt -= n
        for i, b in enumerate(blocks): fat[b] = blocks[i + 1] if i + 1 < n else 0xFFFA
        for b in blocks: img[b * 512:(b + 1) * 512] = bytes([k]) * 512
        files.append((f'FILLER{k:02d}', blocks[0], n))
    ents = [None] * len(files)
    if copy:
        e, data = copy; blocks = list(range(nxt, nxt - len(data), -1)); nxt -= len(data)
        for i, b in enumerate(blocks): fat[b] = blocks[i + 1] if i + 1 < len(blocks) else 0xFFFA; img[b * 512:(b + 1) * 512] = data[i]
        struct.pack_into('<H', e, 2, blocks[0]); files.append((e[4:16].rstrip(b'\0 ').decode(), blocks[0], len(data))); ents.append(e)
    img[254 * 512:255 * 512] = struct.pack('<256H', *fat)
    img[255 * 512:256 * 512] = root
    d = bytearray(512)
    for i, (name, first, n) in enumerate(files):
        if ents[i]: d[i * 32:(i + 1) * 32] = ents[i]; continue
        e = bytearray(32); e[0] = 0x33; struct.pack_into('<H', e, 2, first); e[4:16] = name.encode().ljust(12, b' ')
        e[16:24] = bytes.fromhex('2026120812000002'); struct.pack_into('<HH', e, 24, n, 0); d[i * 32:(i + 1) * 32] = e
    img[253 * 512:254 * 512] = d
    open(out, 'wb').write(img)
    print(f'{out}: {len(files) - (1 if copy else 0)} filler files{", " + files[-1][0] if copy else ""}, {free} free blocks')

main()
