#!/usr/bin/env python3
"""EE float semantics vs SH-4 IEEE: static candidate sites (docs/ABI_AUDIT.md section 17).

SH-4 side (the linked ELF): every function is decoded by recursive descent from its entry (reach(): literal pools,
mova pools and switch tables are data; casesi tables are followed). Counted per function: fdiv (and whether the function holds the EE saturation
literal 0x7F7FFFFF = mips2c dc_ee_divf / mwret eediv), fsqrt (protected when `fabs FRn` precedes it on the same
register), fsrra, ftrc, fcmp/eq|gt, fadd|fsub|fmul|fmac (fmac also alone: fused, section 17), fipr|ftrv, float, PR=1 conversions, FPSCR writes (lds Rm,FPSCR /
lds.l @Rm+,FPSCR). Function kind as in stackarg_audit: translated (mips2c), decomp (GCC), platform (port code; vu = the
VU0 / VU1 emulation objects), lib (KOS, newlib, libgcc), label.
MIPS side (the original SLUS, bin2asm text per function, linked form after routing from abi_link): div.s, rsqrt.s,
sqrt.s, c.*.s, cvt.w.s, add/sub/mul/madd/msub(+a) and VU0 macro ops (vdiv/vsqrt/vrsqrt, vadd.. vmadd.., vftoi*, vitof*,
vmax/vmini), plus exp-255 constants moved into the FPU (`lui rX,0x7F80..0x7FFF|0xFF80..0xFFFF` .. `mtc1 rX` / `sw` +
`lwc1` is not traced): the only way an EE program holds an inf/NaN bit pattern in a register.
usage: . ./env.sh; ~/src/venv/bin/python tools/audit/fpsem_scan.py SNAPDIR [--sh4-only]
  SNAPDIR holds game_*.elf, units.lst, nmcache.pickle, unitclass.pickle of one link (build-abi/fpsem/gdi_1427).
Output: SNAPDIR/sh4_sites.tsv, SNAPDIR/mips_sites.tsv, SNAPDIR/sh4_fp_ranges.tsv (function ranges for the dynamic
report), counts on stdout."""
import os, re, sys, struct, pickle, subprocess, collections
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(PORT, 'tools'))
ABI = os.path.join(PORT, 'build-abi')

SH_COLS = ('fdiv', 'fsqrt', 'fsqrt_raw', 'fsrra', 'ftrc', 'fcmp', 'farith', 'fvec', 'float', 'pr1', 'fpscr_w', 'fmax_lit', 'fmac')


def elf_sections(path):
    """[(name, addr, offset, size, flags)] of an ELF32 little-endian file"""
    b = open(path, 'rb').read()
    shoff, = struct.unpack_from('<I', b, 0x20); shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x2E)
    sh = [struct.unpack_from('<IIIIIIIIII', b, shoff + i * shentsize) for i in range(shnum)]
    so = sh[shstrndx][4]
    nm = lambda o: b[so + o:b.index(b'\0', so + o)].decode()
    return b, [(nm(s[0]), s[3], s[4], s[5], s[2]) for s in sh]


def _s(x, bits): return x - (1 << bits) if x & (1 << (bits - 1)) else x


def case_count(hw, km):
    """entries of the casesi table addressed by the mova at km: GCC bounds the index first (`mov #imm|mov.w lit,rB;
    cmp/hi rB,rI` -> imm+1 entries, cmp/hs -> imm). None when not found."""
    for k in range(km - 1, max(km - 14, -1), -1):
        h = hw[k]
        if h >> 12 == 3 and (h & 15) in (6, 2):   # cmp/hi Rm,Rn (Rn > Rm) / cmp/hs
            rb = (h >> 4) & 15
            for q in range(k - 1, max(k - 10, -1), -1):
                g = hw[q]
                if g >> 12 == 0xE and (g >> 8) & 15 == rb: v = g & 0xFF; break
                if g >> 12 == 0x9 and (g >> 8) & 15 == rb:
                    t = (2 * q + 4 + (g & 0xFF) * 2) // 2   # function-relative halfword index (a is even)
                    if t >= len(hw): return None
                    v = hw[t]; break
            else: return None
            return v + 1 if (h & 15) == 6 else v
    return None


def reach(hw, a):
    """indices of the halfwords reached as code from the function entry (recursive descent): bra/bt/bf targets, delay
    slots, casesi tables (mova T; mov.w|mov.b @(r0,rI),rN; braf rN: entries relative to braf+4, the table ends at the
    lowest case target behind it), braf/jmp through a PC-relative literal. Literal pools, mova pools and switch tables
    are never decoded (a linear sweep reads them as F-line opcodes: 0xFFxx offsets, float constants)."""
    n = len(hw); code = set(); data = set(); work = [0]
    while work:
        i = work.pop()
        while 0 <= i < n and i not in code and i not in data:
            code.add(i); h = hw[i]; pc = a + 2 * i; top = h >> 12; stop = False
            if top == 0xD: t = ((pc & ~3) + 4 + (h & 0xFF) * 4 - a) // 2; data.update((t, t + 1))
            elif top == 0x9: data.add((pc + 4 + (h & 0xFF) * 2 - a) // 2)
            if top == 0xA: work.append(i + 2 + _s(h & 0xFFF, 12)); stop = True                       # bra
            elif (h & 0xF900) == 0x8900: work.append(i + 2 + _s(h & 0xFF, 8))                         # bt bf bt/s bf/s
            elif h == 0x000B or h == 0x002B: stop = True                                              # rts rte
            elif (h & 0xF0FF) == 0x402B:                                                              # jmp @Rn
                stop = True
            elif (h & 0xF0FF) == 0x0023:                                                              # braf Rn
                stop = True; r = (h >> 8) & 15
                for j in range(i - 1, max(i - 6, -1), -1):
                    g = hw[j]
                    if g >> 12 == 0x9 and (g >> 8) & 15 == r:                                        # mov.w @(disp,PC),Rn
                        t = (a + 2 * j + 4 + (g & 0xFF) * 2 - a) // 2
                        if 0 <= t < n: work.append(i + 2 + _s(hw[t], 16) // 2)
                        break
                    if (g & 0xF00F) in (0x000D, 0x000C) and (g >> 8) & 15 == r:                      # mov.w|mov.b @(r0,Rm),Rn
                        km = next((k for k in range(j - 1, max(j - 5, -1), -1) if hw[k] >> 8 == 0xC7), None)   # mova
                        if km is None: break
                        T = (((a + 2 * km) & ~3) + 4 + (hw[km] & 0xFF) * 4 - a) // 2
                        word = (g & 15) == 0xD
                        scale = 2 if any(hw[k] == (0x300C | r << 8 | r << 4) for k in range(j + 1, i)) else 1
                        cnt = case_count(hw, km); lim = n; k = 0
                        while cnt is None or k < cnt:
                            if word:
                                if T + k >= min(lim, n): break
                                e = _s(hw[T + k], 16)
                            else:
                                if T + k // 2 >= min(lim, n): break
                                e = _s((hw[T + k // 2] >> (8 * (k & 1))) & 0xFF, 8) * scale
                            tgt = i + 2 + e // 2
                            if e & 1 or not 0 <= tgt < n: break
                            data.add(T + (k if word else k // 2)); work.append(tgt)
                            if cnt is None and tgt > T: lim = min(lim, tgt)   # no bound found: the table ends at a case behind it
                            k += 1
                        break
            if stop:
                if i + 1 < n and i + 1 not in data:                                                   # delay slot
                    code.add(i + 1); d = hw[i + 1]
                    if d >> 12 == 0xD: t = (((a + 2 * i + 2) & ~3) + 4 + (d & 0xFF) * 4 - a) // 2; data.update((t, t + 1))
                    elif d >> 12 == 0x9: data.add((a + 2 * i + 2 + 4 + (d & 0xFF) * 2 - a) // 2)
                break
            i += 1
    return code - data


def sh4_scan(elf):
    """{function: [addr, kind-free counts...]} over the executable sections, functions from readelf FUNC symbols"""
    b, secs = elf_sections(elf)
    xs = [(a, o, sz) for n, a, o, sz, fl in secs if fl & 4 and sz and a]   # SHF_EXECINSTR
    syms = []
    for l in subprocess.run(['sh-elf-readelf', '-sW', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) >= 8 and p[3] == 'FUNC' and p[6] != 'UND':
            a, sz = int(p[1], 16), int(p[2], 0) if not p[2].startswith('0x') else int(p[2], 16)
            if sz: syms.append((a, sz, p[7][1:] if p[7].startswith('_') else p[7], p[4]))
    syms.sort(); seen = set(); out = {}
    for a, sz, n, bind in syms:
        if a in seen: continue
        seen.add(a)
        sec = next(((sa, so, ss) for sa, so, ss in xs if sa <= a < sa + ss), None)
        if not sec: continue
        sa, so, ss = sec; off = so + (a - sa); end = min(a + sz, sa + ss)
        hw = [struct.unpack_from('<H', b, off + 2 * i)[0] for i in range((end - a) // 2)]
        code = reach(hw, a)
        c = collections.Counter()
        words = {struct.unpack_from('<I', b, off + 4 * k)[0] for k in range((end - a) // 4)} if a % 4 == 0 else set()
        c['fmax_lit'] = int(0x7F7FFFFF in words)
        c['code_hw'] = len(code); c['all_hw'] = len(hw)
        prev = []
        for i, h in enumerate(hw):
            if i not in code: prev = []; continue
            if h >> 12 == 0xF:
                lo = h & 15; s = (h >> 4) & 15; n_ = (h >> 8) & 15
                if lo in (0, 1, 2, 0xE): c['farith'] += 1; c['fmac'] += lo == 0xE   # fmac: fused (section 17)
                elif lo == 3: c['fdiv'] += 1
                elif lo in (4, 5): c['fcmp'] += 1
                elif lo == 0xD:
                    if s == 6:
                        c['fsqrt'] += 1
                        if (0xF05D | n_ << 8) not in prev[-2:]: c['fsqrt_raw'] += 1
                    elif s == 7: c['fsrra'] += 1
                    elif s == 3: c['ftrc'] += 1
                    elif s == 2: c['float'] += 1
                    elif s in (0xA, 0xB): c['pr1'] += 1
                    elif s == 0xE or (s == 0xF and (h & 0x3FF) == 0x1FD): c['fvec'] += 1
            elif (h & 0xF0FF) in (0x406A, 0x4066): c['fpscr_w'] += 1   # lds Rm,FPSCR / lds.l @Rm+,FPSCR
            prev = (prev + [h])[-3:]
        out[a] = (n, end - a, bind, c)
    return out   # by address: local helpers (mips2c dc_ee_divf, decomp statics) repeat names across units


def classifier(snap, elf):
    """name -> translated | decomp | platform | vu | lib | label (stackarg_audit.kind, plus vu for VU emulation objects)"""
    import abi_sweep as W
    units = [l.strip() for l in open(os.path.join(snap, 'units.lst')) if l.strip()]
    nmc = pickle.load(open(os.path.join(snap, 'nmcache.pickle'), 'rb'))
    UC = pickle.load(open(os.path.join(snap, 'unitclass.pickle'), 'rb')) if os.path.exists(os.path.join(snap, 'unitclass.pickle')) else {}
    defobj = collections.defaultdict(list)
    for o in units:
        e = nmc.get(o)
        if e:
            for t, n in e[1]:
                if t in 'TtWw': defobj[n[1:] if n.startswith('_') else n].append(o)
    B = os.path.join(PORT, 'build'); plat = {}
    objs = subprocess.run(['find', B, '-name', '*.o', '-not', '-path', B + '/game/obj/*', '-not', '-path', B + '/game/ocache/*',
                           '-not', '-path', B + '/mwabi/*', '-not', '-path', B + '/mips2c/*', '-not', '-path', B + '/test*'],
                          capture_output=True, text=True).stdout.split()
    for o in objs:
        for l in subprocess.run(['sh-elf-nm', '--defined-only', o], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) == 3 and p[1] in 'TtWw': plat.setdefault(p[2][1:] if p[2].startswith('_') else p[2], o)
    def asm_obj(o):
        if '/obj/bin2asm/' in o or '/obj/asm/' in o: return True
        try: src = W.unit_of(o)[0]
        except Exception: return False
        e = UC.get(src)
        if e: return bool(e[1][0])
        try: return bool(W.is_asm_unit(src)[0])
        except Exception: return False
    K = {}
    def kind(n):
        if n in K: return K[n]
        os_ = defobj.get(n, [])
        if os_: k = 'translated' if asm_obj(os_[0]) else 'decomp'
        elif n in plat: k = 'vu' if re.search(r'/(vu0|vu1)/|dc_vu[01]|vu1_|vu0_', plat[n]) else 'platform'
        else: k = 'lib'
        K[n] = k; return k
    return kind


# ---- MIPS side
MIPS_CLS = {
    'div.s': 'div', 'rsqrt.s': 'rsqrt', 'sqrt.s': 'sqrt', 'cvt.w.s': 'cvtws', 'cvt.s.w': 'cvtsw',
    'c.lt.s': 'cmp', 'c.le.s': 'cmp', 'c.eq.s': 'cmp', 'c.f.s': 'cmp', 'c.un.s': 'cmp', 'c.olt.s': 'cmp', 'c.ole.s': 'cmp',
    'add.s': 'arith', 'sub.s': 'arith', 'mul.s': 'arith', 'madd.s': 'arith', 'msub.s': 'arith', 'adda.s': 'arith',
    'suba.s': 'arith', 'mula.s': 'arith', 'madda.s': 'arith', 'msuba.s': 'arith', 'max.s': 'minmax', 'min.s': 'minmax',
    'vdiv': 'vdiv', 'vsqrt': 'vsqrt', 'vrsqrt': 'vrsqrt',
}
def mips_cls(mn):
    if mn in MIPS_CLS: return MIPS_CLS[mn]
    if mn == 'c1': return 'sqrt'   # undecoded EE sqrt.s (mips2c decodes it)
    if re.match(r'v(add|sub|mul|madd|msub|opmula|opmsub|clip)', mn): return 'varith'
    if re.match(r'vftoi', mn): return 'vftoi'
    if re.match(r'vitof', mn): return 'vitof'
    if re.match(r'v(max|mini)', mn): return 'vminmax'
    return None
MIPS_COLS = ('div', 'rsqrt', 'sqrt', 'vdiv', 'vsqrt', 'vrsqrt', 'cmp', 'cvtws', 'cvtsw', 'arith', 'minmax', 'varith',
             'vftoi', 'vitof', 'vminmax', 'infnan_const')


def mips_scan():
    import ret_abi as R
    import abi_link as L
    lk = L.Link()
    form = {}
    for o in lk.objs:
        k = lk.kind(o)
        if k in ('translated', 'decomp'):
            for x in lk.unit_addrs(o): form.setdefault(x, 'translated' if k == 'translated' else 'decomp')
    rset, fbset, pts, fpb = R.routed(__import__('gamelink').index()[0])
    for x in list(form):
        if x in rset and form[x] == 'decomp': form[x] = 'translated'
    funcs = sorted(int(l.split()[0], 16) for l in open(os.path.join(ABI, 'funcaddrs.txt')) if l.strip())
    out = {}
    for k, a in enumerate(funcs):
        e = funcs[k + 1] if k + 1 < len(funcs) else a + 4
        if a not in form or not (0xD0000 <= a < 0x6FF1E4) or e - a > 0x10000 or e <= a: continue
        try: body = R.M.parse(R.B.asm_text(a, e - a))[0][1]
        except Exception: continue
        c = collections.Counter(); lui = {}
        for kind, mn, ops in body:
            if kind != 'ins': continue
            cl = mips_cls(mn)
            if cl: c[cl] += 1
            if mn == 'lui' and len(ops) == 2:
                try: v = int(ops[1], 0) & 0xFFFF
                except ValueError: v = None
                if v is not None and (0x7F80 <= v <= 0x7FFF or 0xFF80 <= v <= 0xFFFF): lui[ops[0]] = v
                else: lui.pop(ops[0], None)
            elif mn == 'mtc1' and ops and ops[0] in lui: c['infnan_const'] += 1
            elif ops and mn not in ('sw', 'sd', 'sq', 'swc1') and ops[0] in lui: lui.pop(ops[0], None)
        if c: out[a] = (form[a], c)
    return out


def main():
    args = [x for x in sys.argv[1:] if not x.startswith('--')]
    snap = args[0] if args else os.path.join(ABI, 'fpsem', 'gdi_1427')
    elf = os.path.join(snap, next(f for f in sorted(os.listdir(snap)) if f.startswith('game_') and f.endswith('.elf')))
    sh = sh4_scan(elf); kind = classifier(snap, elf)
    tot = collections.defaultdict(collections.Counter)
    gk = None   # a LOCAL function takes the kind of the preceding global one (same object: units link contiguously)
    with open(os.path.join(snap, 'sh4_sites.tsv'), 'w') as f, open(os.path.join(snap, 'sh4_fp_ranges.tsv'), 'w') as fr:
        f.write('function\taddr\tsize\tkind\t' + '\t'.join(SH_COLS) + '\n')
        for a, (n, sz, bind, c) in sorted(sh.items()):
            if bind == 'LOCAL' and gk: k = gk
            else: k = kind(n); gk = k
            fr.write(f'{a:08x}\t{sz}\t{n}\t{k}\n')
            tot[k]['code_hw'] += c['code_hw']; tot[k]['all_hw'] += c['all_hw']
            if not any(c[x] for x in SH_COLS if x != 'fmax_lit'): continue
            f.write(f'{n}\t{a:08x}\t{sz}\t{k}\t' + '\t'.join(str(c[x]) for x in SH_COLS) + '\n')
            tot[k].update({x: c[x] for x in SH_COLS}); tot[k]['functions'] += 1
            if c['fdiv'] and not c['fmax_lit']: tot[k]['fdiv_nosat'] += c['fdiv']; tot[k]['fdiv_nosat_fn'] += 1
    print('fpsem_scan SH-4 (' + os.path.basename(elf) + '): FP functions / fdiv (no EE literal) / fsqrt (no fabs) / fsrra / ftrc / fcmp / '
          'fadd-fsub-fmul-fmac (fmac) / fipr-ftrv / float / PR=1 cnv / FPSCR writes; code = halfwords reached as code')
    for k in ('translated', 'decomp', 'vu', 'platform', 'lib'):
        c = tot[k]
        print(f'  {k:10s} {c["functions"]:6d} fn  fdiv {c["fdiv"]:5d} ({c["fdiv_nosat"]:4d} in {c["fdiv_nosat_fn"]:3d} fn)  fsqrt {c["fsqrt"]:4d} '
              f'({c["fsqrt_raw"]:3d})  fsrra {c["fsrra"]:3d}  ftrc {c["ftrc"]:5d}  fcmp {c["fcmp"]:6d}  farith {c["farith"]:7d} '
              f'({c["fmac"]:5d})  fvec {c["fvec"]:4d}  float {c["float"]:5d}  pr1 {c["pr1"]:3d}  fpscr_w {c["fpscr_w"]:3d}  '
              f'code {100 * c["code_hw"] / max(1, c["all_hw"]):.1f}%')
    if '--sh4-only' in sys.argv: return
    ms = mips_scan(); mt = collections.defaultdict(collections.Counter)
    with open(os.path.join(snap, 'mips_sites.tsv'), 'w') as f:
        f.write('addr\tform\t' + '\t'.join(MIPS_COLS) + '\n')
        for a, (fm, c) in sorted(ms.items()):
            f.write(f'{a:08X}\t{fm}\t' + '\t'.join(str(c[x]) for x in MIPS_COLS) + '\n')
            mt[fm].update(c); mt[fm]['functions'] += 1
            for x in MIPS_COLS:
                if c[x]: mt[fm][x + '_fn'] += 1
    print('fpsem_scan MIPS (original, linked functions by form): sites (functions)')
    for fm in ('translated', 'decomp'):
        c = mt[fm]
        print(f'  {fm:10s} {c["functions"]:6d} fn  ' + '  '.join(f'{x} {c[x]} ({c[x + "_fn"]})' for x in MIPS_COLS if c[x]))


if __name__ == '__main__':
    main()
