#!/usr/bin/env python3
"""Read PS2 addresses from a flycast RAM dump (tests/vmu/mkwatch.py --ramdump-at / ram_exit.bin) of the port.
Address map (dc_psmem.c, serial "psmem: mapped ... phys 0x8c600000" and "psmem: heap ... at PS2 0xa00000"):
  PS2 0x700000-0x9FFFFF -> RAM offset = address (window, phys 0x0C000000 + address)
  PS2 0xA00000-0xAFFFFF -> heap page 0 = reclaimed text page, RAM 0x600000 + (address - 0xA00000)
  PS2 0xB00000-        -> RAM 0xA00000 + (address - 0xB00000)          (MEM = phys of the window, default 0x0C600000)
  0x8C....../0x0C...... -> DC address
usage: ramrd.py DUMP ADDR[,OFF...] [WORDS]   (ADDR,OFF: follow pointers like wait_mem; prints WORDS words)"""
import struct, sys
def off(a, mem=0x0C600000):
    a &= 0x1FFFFFFF
    if 0x0C000000 <= a < 0x0E000000: return a - 0x0C000000
    if 0x700000 <= a < 0xA00000: return a - 0x600000 + (mem - 0x0C000000)
    if 0xA00000 <= a < 0xB00000: return (mem - 0x0C000000) + a - 0xA00000
    if 0xB00000 <= a < 0x2000000: return (mem - 0x0C000000) + 0x400000 + a - 0xB00000
    raise ValueError('unmapped %#x' % a)
def rd(ram, a, n=4): o = off(a); return ram[o:o + n]
def w(ram, a): return struct.unpack('<I', rd(ram, a))[0]
def chain(ram, spec):
    c = [int(x, 0) for x in spec.split(',')]
    a = c[0]
    for k in c[1:]: a = w(ram, a) + k
    return a
if __name__ == '__main__':
    ram = open(sys.argv[1], 'rb').read()
    a = chain(ram, sys.argv[2]); n = int(sys.argv[3], 0) if len(sys.argv) > 3 else 16
    for i in range(0, n, 4):
        ws = [w(ram, a + 4 * (i + j)) for j in range(min(4, n - i))]
        b = b''.join(struct.pack('<I', x) for x in ws)
        print('%08x: %s  %s' % (a + 4 * i, ' '.join('%08x' % x for x in ws), ''.join(chr(c) if 32 <= c < 127 else '.' for c in b)))
