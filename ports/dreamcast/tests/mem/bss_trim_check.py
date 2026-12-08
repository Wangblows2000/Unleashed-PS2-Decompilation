#!/usr/bin/env python3
"""Mapping-coverage check for src/mem/bss_trim.patch proposals 2 and 4 (sparse EE / GS-privileged register shadows).

  bss_trim_check.py <patched dc_ps2hw.c>

Proves the sparse shadows are behaviour-neutral for every register address the port or the game can reach:
  1. blk10[] is injective (no two 256-byte EE blocks share backing storage) and fits NBLK10.
  2. Every EE register address named in the port sources (0x1000xxxx literals in src/**) and every constant
     EE register address the ORIGINAL game forms (lui 0x1000 / 0x1001 + load/store/addiu offset, static scan of
     orig/SLUS_218.46) lands in a backed block, i.e. never in the reserved-range overflow table.
  3. gs_reg() maps 0x12000000-0x120000F8 to gspriv[off >> 3] unchanged (dc_gs_pvr_priv_write reads DISPFB1/2 and
     DISPLAY1/2 there) and 0x12001000-0x120010F8 to distinct slots 32..63; the GS addresses the game forms
     (lui 0x1200 + offset) are all backed.
Exit status 0 = all hold."""
import os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.abspath(os.path.join(HERE, '..', '..'))
REPO = os.path.abspath(os.path.join(PORT, '..', '..'))

def blk10_of(src):
    m = re.search(r'#define NBLK10 (\d+)', src); n = int(m.group(1))
    body = re.search(r'blk10\[256\] = \{(.*?)\};', src, re.S).group(1)
    return n, {int(k, 16): int(v) for k, v in re.findall(r'\[0x([0-9A-Fa-f]+)\] = (\d+)', body)}

def port_literals():
    out = {}
    for d, _, fs in os.walk(os.path.join(PORT, 'src')):
        for fn in fs:
            if not fn.endswith(('.c', '.h', '.cpp')): continue
            p = os.path.join(d, fn)
            code = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', open(p, errors='replace').read(), flags=re.S)   # code only
            for a in re.findall(r'0x1000([0-9A-Fa-f]{4})u?\b', code):
                out.setdefault(int(a, 16), set()).add(os.path.relpath(p, PORT))
    return out

LDST = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x37, 0x3F, 0x1E, 0x1F, 0x31, 0x39}
def game_constants(hi_vals):
    """constant addresses formed as lui rt,hi ; ... op x, imm(rt) within the next 16 instructions (until rt is
    redefined or control leaves): returns {address: [instruction addresses]}"""
    b = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
    out = {}
    nw = (len(b) - 0x200) // 4
    words = struct.unpack_from('<%dI' % nw, b, 0x200)
    for i, w in enumerate(words):
        if w >> 26 != 0x0F or (w & 0xFFFF) not in hi_vals: continue
        rt = (w >> 16) & 31; hi = (w & 0xFFFF) << 16
        for j in range(i + 1, min(i + 17, nw)):
            x = words[j]; op = x >> 26; rs = (x >> 21) & 31; rd_t = (x >> 16) & 31
            imm = x & 0xFFFF; imm = imm - 0x10000 if imm & 0x8000 else imm
            if rs == rt and (op in LDST or op in (0x09, 0x19)):            # load/store, addiu/daddiu from the base
                out.setdefault((hi + imm) & 0xFFFFFFFF, []).append(0xD0000 + 4 * j)
            gpr_load = op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37, 0x1E, 0x1A, 0x1B)
            if (gpr_load or 0x08 <= op <= 0x0F or op in (0x18, 0x19)) and rd_t == rt: break   # I-type writes rt
            if op in (0, 0x1C) and (x >> 11) & 31 == rt: break                                # R-type / MMI writes rt
            if op in (2, 3) or (op == 0 and (x & 63) in (8, 9)): break
    return out

def gs_reg(o):
    o &= 0x1FF8
    if o < 0x100: return o >> 3
    if 0 <= o - 0x1000 < 0x100: return 32 + ((o - 0x1000) >> 3)
    return None

def main():
    src = open(sys.argv[1]).read()
    n, blk = blk10_of(src); bad = 0
    vals = sorted(blk.values())
    if vals != list(range(1, n + 1)): print('FAIL blk10 not a bijection onto 1..%d: %s' % (n, vals)); bad += 1
    else: print('ok   blk10: %d backed 256-byte blocks, injective, %d bytes (was 65536)' % (n, n * 256))
    lit = port_literals()
    miss = {a: fs for a, fs in lit.items() if (a >> 8) not in blk}
    for a, fs in sorted(miss.items()): print('FAIL port literal 0x1000%04X unbacked (%s)' % (a, ', '.join(sorted(fs)))); bad += 1
    print('ok   port sources: %d distinct EE register literals, %d unbacked' % (len(lit), len(miss)))
    g = game_constants({0x1000, 0x1001, 0x1200, 0x1201})
    ee = {a: s for a, s in g.items() if 0x10000000 <= a < 0x10010000}
    eem = {a: s for a, s in ee.items() if ((a & 0xFFFF) >> 8) not in blk}
    for a, s in sorted(eem.items()): print('FAIL game EE address %08X unbacked (at %s)' % (a, ' '.join('%06X' % x for x in s[:4]))); bad += 1
    print('ok   game binary: %d distinct constant EE register addresses (%d sites), %d unbacked' %
          (len(ee), sum(len(s) for s in ee.values()), len(eem)))
    gs = {a: s for a, s in g.items() if 0x12000000 <= a < 0x12002000}
    gsm = {a: s for a, s in gs.items() if gs_reg(a) is None}
    for a, s in sorted(gsm.items()): print('FAIL game GS address %08X unbacked (at %s)' % (a, ' '.join('%06X' % x for x in s[:4]))); bad += 1
    print('ok   game binary: %d distinct constant GS privileged addresses, %d unbacked' % (len(gs), len(gsm)))
    idx = {}
    for o in list(range(0, 0x100, 8)) + list(range(0x1000, 0x1100, 8)):
        k = gs_reg(o)
        if k in idx: print('FAIL gs_reg collision %04X %04X' % (idx[k], o)); bad += 1
        idx[k] = o
        if o < 0x100 and k != o >> 3: print('FAIL gs_reg %04X moved' % o); bad += 1
    for o in (0x70, 0x80, 0x90, 0xA0):
        if gs_reg(o) != o >> 3: print('FAIL DISPFB/DISPLAY %02X index changed' % o); bad += 1
    if not re.search(r'if \(o < 0x100u\) return &gspriv\[o >> 3\];', src): print('FAIL gs_reg source differs from the model'); bad += 1
    print('ok   gs_reg: 64 slots injective, DISPFB/DISPLAY indices unchanged' if not bad else '')
    print('BSS_TRIM_CHECK %s' % ('PASS' if not bad else 'FAIL %d' % bad))
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())
