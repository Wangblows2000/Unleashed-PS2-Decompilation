"""world_mem.py RUNDIR DUMP: the PS2's memory out of a RAM dump of a run (run_script.py: "dump NAME" -> RUNDIR/NAME.ram, serial_fields.txt).
mem.bin = 32 MB, miss.bin = 1 for every 4 KB page that was paged out (an access there stops the run)"""
import sys, struct, re, os
run, name = sys.argv[1:3]
R = open('%s/%s.ram' % (run, name), 'rb').read()
elf = open(os.environ['EE_ELF'], 'rb').read()[0x200:0x200 + 8006656]
LO, END = 0xD0000, 0xD0000 + len(elf)
tabs = {}
for l in open(run + '/serial_fields.txt', errors='replace'):
    m = re.search(r'vmem: anon table va (\w+) size (\w+) shift (\d+) apt (\w+)', l)
    if m: tabs[int(m[1], 16)] = (int(m[2], 16), int(m[3]), int(m[4], 16) & 0xFFFFFF)
if not tabs: sys.exit('no "vmem: anon table" line in serial_fields.txt')
M = bytearray(0x2000000); M[LO:END] = elf
miss = bytearray(b'\1' * 0x2000); miss[LO >> 12:END >> 12] = bytes((END >> 12) - (LO >> 12))
gone = 0
for va, (size, k, tab) in tabs.items():
    if va >= 0x2000000: continue
    for i in range(size >> k):
        w, = struct.unpack_from('<I', R, tab + 4 * i); a = va + (i << k); e = a + (1 << k)
        if w: M[a:e] = R[w & 0xFFFFFF:(w & 0xFFFFFF) + (1 << k)]
        elif e > END: gone += 1
        miss[a >> 12:e >> 12] = bytes([0 if w or e <= END else 1]) * ((e - a) >> 12)
# code addresses in the game's data are patched at build time: the ELF's again (those in the heap: psaddr in world.c)
for a in range(0x700000, END, 4):
    w, = struct.unpack_from('<I', M, a); o, = struct.unpack_from('<I', elf, a - LO)
    if w != o and w >= 0x40000000 and LO <= o < 0x6FF1E4: struct.pack_into('<I', M, a, o)
u = lambda a: struct.unpack_from('<I', M, a)[0]
w = u(u(u(0x872F48) + 0x170))
print('%s: update %d, world %X, locks %d %d (not 0 0: in the middle of a step), pages out %d' % (name, u(0x874524), w, u(w + 0x84), u(w + 0x88), gone))
open('mem.bin', 'wb').write(M); open('miss.bin', 'wb').write(miss)
