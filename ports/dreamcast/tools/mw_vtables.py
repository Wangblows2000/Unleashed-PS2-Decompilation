#!/usr/bin/env python3
"""Recover the original vtable address of every MWCC class vtable referenced by decomp functions.
usage: mw_vtables.py OUT.csv [FILE...]   (default: every non-template, non-asm .cpp containing 'virtual')

Each file is compiled with the matched MW compiler (tools/local/mwcps2 via wibo, flags from
config/compiler.json). For every global FUNC whose original address is known (file name `_XXXXXXXX.cpp` or
family `/* SLUS_218.46 0x... */` marker + `// SYMBOL:`), HI16/LO16 relocation pairs against `__vt__*`
symbols are resolved from the ORIGINAL instruction words at that address (functions are matched, so the
relocation offsets line up). Output rows: class_symbol, vtable_address, file, function_address.
Classes resolving to more than one address are reported as conflicts (row value 'CONFLICT')."""
import json, os, re, struct, subprocess, sys, tempfile, shutil
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
SRC = os.path.join(REPO, 'src'); LOCAL = os.path.join(REPO, 'tools', 'local')
CFG = json.load(open(os.path.join(REPO, 'config', 'compiler.json')))
CDIR = os.path.join(LOCAL, 'mwcps2', CFG['default_compiler'])
ELF = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
BASE, FOFF = 0x000D0000, 0x200

def orig_word(addr):
    return struct.unpack_from('<I', ELF, FOFF + addr - BASE)[0]

DATA_LO, DATA_HI = 0x006FF200, 0x009A6980   # original data image (tools/make_psdata.py window; text ends 0x6FF1E0)
def valid_vtable(a):
    """MW vtable shape in the original image: 4-aligned inside the data window, {RTTI pointer (data window),
    -(vptr offset in the object) (0, or e.g. 0xFFFFFFE0 for a vptr at +0x20), slots...}"""
    if a & 3 or not (DATA_LO <= a < DATA_HI - 8) or FOFF + a - BASE + 8 > len(ELF): return False
    rtti, adj = orig_word(a), orig_word(a + 4)
    return DATA_LO <= rtti < DATA_HI and (adj == 0 or (adj >= 0xFFFFF000 and not adj & 3))

def compile_mw(path, inst=None):
    """inst: family instance k (files with `#if FAMILY_INSTANCE == k` blocks compile one instance per translation unit,
    as tools/scripts/match_family.py does; without the define only instance 0 is seen by the preprocessor)."""
    with tempfile.TemporaryDirectory() as td:
        for f in os.listdir(CDIR): shutil.copy(os.path.join(CDIR, f), td)
        env = dict(os.environ, MWCIncludes=os.path.join(REPO, 'include'))
        r = subprocess.run([os.path.join(LOCAL, 'wibo'), './mwccps2.exe', *CFG['default_flags'].split(), *([f'-DFAMILY_INSTANCE={inst}'] if inst is not None else []), '-c', os.path.abspath(path), '-o', 'out.o'],
                           cwd=td, env=env, capture_output=True, text=True, timeout=300)
        p = os.path.join(td, 'out.o')
        return open(p, 'rb').read() if r.returncode == 0 and os.path.exists(p) else None

def elf_funcs_relocs(d):
    shoff, = struct.unpack_from('<I', d, 0x20); shnum, shstr = struct.unpack_from('<HH', d, 0x30)
    sh = [struct.unpack_from('<10I', d, shoff + 40 * i) for i in range(shnum)]
    def sname(tab, off):
        b = sh[tab][4] + off; return d[b:d.index(b'\0', b)].decode('latin1')
    syms = []; funcs = {}; rels = []
    for i, s in enumerate(sh):
        if s[1] == 2:  # SYMTAB
            for j in range(s[5] // 16):
                nm, val, sz, info, oth, shn = struct.unpack_from('<IIIBBH', d, s[4] + 16 * j)
                name = sname(s[6], nm); syms.append(name)
                if info & 15 == 2 and (info >> 4) == 1: funcs[name] = (shn, val, sz)
    for i, s in enumerate(sh):
        if s[1] == 9:  # REL
            for j in range(s[5] // 8):
                off, info = struct.unpack_from('<II', d, s[4] + 8 * j)
                rels.append((s[7], off, info & 0xFF, syms[info >> 8]))
    secoff = {i: s[4] for i, s in enumerate(sh)}
    return funcs, rels, secoff

INST_RE = re.compile(r'^(/\* SLUS_218\.46 0x[0-9A-F]{8}[^\n]*\n)#if FAMILY_INSTANCE == (\d+)\n(.*?)^#endif', re.M | re.S)

def instances(path):
    """family instances that declare virtuals: [(k, marker line + block text)]; [] for a single-unit file"""
    t = open(path, errors='replace').read()
    return [(int(m.group(2)), m.group(1) + m.group(3)) for m in INST_RE.finditer(t) if 'virtual' in m.group(3)]

def targets(path, text=None):
    """function symbol -> original address. A single-function file `<name>_<ADDR>.cpp` names its entry by `// SYMBOL:`,
    by the renaming trailer `/* <name> was func_<ADDR> ...`, by its stem `<name>`, or `func_<ADDR>` (all candidates;
    one() keeps those the MW object defines). '*' = the file's address for the single-candidate fallback."""
    t = text if text is not None else open(path, errors='replace').read(); out = {}
    m = re.search(r'(?:^|/)(\w*?)_?([0-9A-F]{8})\.cpp$', path)
    for mm in re.finditer(r'/\* SLUS_218\.46 0x([0-9A-F]{8}).*?\n(?:.*\n){0,12}?// SYMBOL: (\S+)', t):
        out[mm.group(2)] = int(mm.group(1), 16)
    if m and not out:
        a = int(m.group(2), 16)
        sm = re.search(r'// SYMBOL: (\S+)', t)
        if sm: out[sm.group(1)] = a
        for wm in re.finditer(r'/\* (\w+) was func_%s\b' % m.group(2), t): out[wm.group(1)] = a
        if m.group(1): out[m.group(1)] = a
        out[f'func_{m.group(2)}'] = a
        out['*'] = a
    return out
# MW operator new / delete (global or class-static) defined by a unit for its own `new`: never the unit's entry
OPFUNC = re.compile(r'__(?:nw|dl|nwa|dla)__')

def one(job):
    path, inst, text = job if isinstance(job, tuple) else (job, None, None)
    rows = []
    d = compile_mw(path, inst)
    if d is None: return path, None
    funcs, rels, secoff = elf_funcs_relocs(d)
    tg = targets(path, text)
    if '*' in tg and len(funcs) >= 1 and not any(n in funcs for n in tg if n != '*'):
        cand = [n for n in funcs if (not n.startswith('__dt__') and not OPFUNC.match(n)) or len(funcs) == 1]
        if len(cand) == 1: tg[cand[0]] = tg['*']
    if not any(n in funcs for n in tg if n != '*') and any(s.startswith('__vt__') for _, _, _, s in rels):
        return path, ('unmapped', sorted(funcs))   # the unit forms vtables but no function maps to its address
    for fname, addr in tg.items():
        if fname not in funcs: continue
        if not (BASE <= addr < BASE + len(ELF) - FOFF): continue   # overlay functions: not in the main ELF image
        shn, val, sz = funcs[fname]
        his = {}
        for sec, off, typ, sym in sorted(rels, key=lambda r: r[1]):
            if sec != shn or not (val <= off < val + sz) or not sym.startswith('__vt__'): continue
            w = orig_word(addr + off - val)
            cw = struct.unpack_from('<I', d, secoff[shn] + off)[0]   # compiled word: in-place addend (REL)
            if typ == 5: his[(sym, (w >> 16) & 31)] = ((w & 0xFFFF) << 16, (cw & 0xFFFF) << 16)   # key: lui rt
            elif typ == 6 and (sym, (w >> 21) & 31) in his:   # LO16 base register rs pairs with that lui
                hv = his[(sym, (w >> 21) & 31)]
                sx = lambda v: (v & 0xFFFF) - 0x10000 if v & 0x8000 else v & 0xFFFF
                val_o = hv[0] + sx(w); add = hv[1] + sx(cw)
                va = (val_o - add) & 0xFFFFFFFF
                if not valid_vtable(va): continue   # mispaired relocation in a non-matching unit (reported in rejects)
                rows.append((sym, va, os.path.relpath(path, REPO), addr))
    return path, rows

def main():
    out = sys.argv[1]; files = sys.argv[2:]
    if not files:
        for dd, _, fs in os.walk(SRC):
            if '/asm' in dd or '/templates' in dd: continue
            files += [os.path.join(dd, f) for f in fs if f.endswith('.cpp') and 'virtual' in open(os.path.join(dd, f), errors='replace').read()]
    jobs = []
    for f in files:   # family files: one job per instance (its marker + SYMBOL live inside the #if block)
        inst = instances(f)
        if '#if FAMILY_INSTANCE' in open(f, errors='replace').read(): jobs += [(f, k, blk) for k, blk in inst]
        else: jobs.append(f)
    res = list(ThreadPoolExecutor(int(os.environ.get('JOBS', '8'))).map(one, jobs))
    vt = {}; fails = []; unmapped = []; seen = {}
    for p, rows in res:
        if rows is None: fails.append(p); continue
        if isinstance(rows, tuple): unmapped.append((p, rows[1])); continue
        for sym, a, f, fa in rows: vt.setdefault(sym, set()).add(a); seen.setdefault((sym, a), []).append((f, fa))
    with open(out, 'w') as fh:
        fh.write('class_symbol,vtable_address\n')
        for sym in sorted(vt):
            fh.write(f'{sym},{"CONFLICT" if len(vt[sym]) > 1 else "0x%08X" % next(iter(vt[sym]))}\n')
    for sym in sorted(k for k, v in vt.items() if len(v) > 1):   # conflict detail: which functions saw which address
        for a in sorted(vt[sym]):
            fs = seen[(sym, a)]
            print(f'CONFLICT {sym} 0x{a:08X}: {len(fs)} functions, e.g. ' + ', '.join(f'{f}@0x{fa:X}' for f, fa in fs[:3]), file=sys.stderr)
    for p in fails: print(f'MW_COMPILE_FAIL {os.path.relpath(p, REPO)}', file=sys.stderr)
    for p, fs in unmapped: print(f'UNMAPPED {os.path.relpath(p, REPO)}: MW functions {" ".join(fs[:6])}', file=sys.stderr)
    print(f'files {len(files)} jobs {len(jobs)} mw_compile_fail {len(fails)} unmapped {len(unmapped)} '
          f'vtable_symbols {len(vt)} conflicts {sum(len(v) > 1 for v in vt.values())}')

if __name__ == '__main__': main()
