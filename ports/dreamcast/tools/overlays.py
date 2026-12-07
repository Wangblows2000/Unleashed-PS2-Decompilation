#!/usr/bin/env python3
"""Build-time translation of the 11 MWo3 code overlays (PS2ROOT/BIN/*.BIN) for the SH-4 build.

MWo3 (all fields little endian; no relocations, addresses absolute):
  +00 'MWo3'  +04 id  +08 load address  +0C text size  +10 data size  +14 bss size
  +18/+1C static-initialiser table [lo,hi) (code pointers, run by func_00539FB0)  +20 name[32]; code at +0x40.
  File = 0x40 header + text + data, loaded verbatim at `load` (header included); bss follows and is zeroed
  by the loader (func_0053B870, replaced by dc_overlay_load). Regions: ENM_DAY/ENM_NIGH share 0x008CEA00,
  the nine boss overlays share 0x00983B00; one overlay is resident per region.

usage: overlays.py gen   [--out DIR] [--only NAME,..]   asm chunks + manifest.json + overlay_tab.c + roots.txt
       overlays.py build [--out DIR] [--funcs F] [--jobs N] [--only ..]   gen, then mips2c + kos-c++ -> DIR/obj, DIR/objs.list
Needs ~/src/venv python (rabbitizer). Output is deterministic. Original BINs: $UNLEASHED_GAME/PS2ROOT/BIN (~/Desktop/game)."""
import argparse, bisect, json, os, re, struct, subprocess, sys
import rabbitizer as rz

HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(HERE); REPO = os.path.dirname(os.path.dirname(PORT))
ELF = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
BASE, FOFF = 0x000D0000, 0x200
MAIN_END = 0x008CEA00                 # first overlay region (end of main bss)
REGIONS = {0x008CEA00: 0x00983B00, 0x00983B00: 0x009A6980}   # region start -> end
NAMES = ['ENM_DAY', 'ENM_NIGH', 'BEETLE', 'PHOENIX', 'MORAY', 'RAYBIRD', 'LANCER', 'DRAGOON', 'GAIA_2ND', 'GAIA_1ST', 'KEEPER']
CHUNK = 40                            # functions per generated unit (compile time/memory)

def mw(a): return struct.unpack_from('<I', ELF, FOFF + a - BASE)[0] if BASE <= a < BASE + 0x7A2C00 else 0

class Ovl:
    def __init__(s, name, bindir):
        s.name = name; s.img = open(os.path.join(bindir, name + '.BIN'), 'rb').read()
        h = struct.unpack_from('<8I', s.img, 0)
        assert h[0] == 0x336F574D, name
        s.id, s.load, s.text, s.data, s.bss, s.sinit_lo, s.sinit_hi = h[1:]
        assert 0x40 + s.text + s.data == len(s.img), name
        s.cstart = s.load + 0x40; s.cend = s.load + 0x40 + s.text; s.fend = s.load + len(s.img)
        s.region = max(r for r in REGIONS if r <= s.load)
    def w(s, a): return struct.unpack_from('<I', s.img, a - s.load)[0]
    def ins(s, a): return rz.Instruction(s.w(a), vram=a, category=rz.InstrCategory.R5900)
    def sym(s, a): return f'ovl_{s.name}_{a:08X}'

def inventory():
    inv = {}
    for l in open(os.path.join(REPO, 'analysis', 'functions', 'inventory.tsv')).read().splitlines()[1:]:
        c = l.split('\t')
        if c[0].startswith('PS2ROOT/BIN/'): inv.setdefault(c[0][12:-4], []).append((int(c[1], 16), int(c[2])))
        elif c[0] == 'SLUS_218.46': inv.setdefault('SLUS', []).append((int(c[1], 16), int(c[2])))
    return inv

def is_ra(i): return i.getOpcodeName() == 'jr' and i.disassemble().split()[-1] in ('$ra', 'ra')

def flow_end(o, addr, cap):
    """End of the function at addr: after the delay slot of a `jr ra` / outward `j` once no branch reaches further."""
    far = addr; a = addr
    while a < cap:
        i = o.ins(a)
        if i.isBranch() and not i.isJump(): far = max(far, a + i.getBranchOffset())
        if is_ra(i) and a + 8 > far: return a + 8
        if i.getOpcodeName() == 'j' and not (addr <= i.getInstrIndexAsVram() < a) and a + 8 > far: return a + 8
        a += 4
    return cap

def discover(o, inv, mainset):
    """-> (funcs {start: end}, info). Starts: inventory + jal targets + code pointers in data + sinit; gaps swept linearly."""
    inside = lambda a: o.cstart <= a < o.cend and not a & 3
    known = {a for a, _ in inv}
    known |= {a for a in (mw(0) for _ in ()) }
    for a in range(o.cstart, o.cend, 4):
        i = o.ins(a)
        if i.getOpcodeName() == 'jal':
            t = i.getInstrIndexAsVram()
            if inside(t): known.add(t)
    for a in range(o.cend, o.fend - 3, 4):            # own data: code pointers
        if inside(o.w(a)): known.add(o.w(a))
    # main data code pointers into this region (vtables of overlay classes live in the main executable's data)
    for a in range(0x00600000, 0x0083A0E0 + 0x100000, 4):
        if a >= BASE + 0x7A2C00: break
        if inside(mw(a)): known.add(mw(a))
    # The inventory (Ghidra) splits MW tail-merged epilogues into bogus functions: use it only as hint, never for extents.
    hard = {a for a in known if a not in {x for x, _ in inv}}  # (jal/pointer targets are added next)
    jal_t = set()
    for a in range(o.cstart, o.cend, 4):
        i = o.ins(a)
        if i.getOpcodeName() == 'jal':
            t = i.getInstrIndexAsVram()
            if inside(t): jal_t.add(t)
    hard = sorted(jal_t)   # pointer words may be jump-table case labels (mid-function): never entry evidence by themselves
    invset = {x for x, _ in inv}; funcs = {}; info = {'swept': 0, 'nested': 0, 'data_funcs': 0}
    pos = o.cstart
    def add(start):
        end = flow_end(o, start, o.cend); funcs[start] = end; return end
    ks = sorted(known)
    while pos < o.cend:
        if o.w(pos) == 0: pos += 4; continue
        end = add(pos)
        if pos not in invset: info['swept'] += 1
        for h in hard:   # real entry points (jal / pointer targets) inside this extent get their own copy
            if pos < h < end and h not in funcs: add(h); info['nested'] += 1
        pos = end
    # code in the data part (compiler-generated static initialisers, referenced by the sinit table +0x18..+0x1C and by jal)
    work = [o.w(a) for a in range(o.sinit_lo, o.sinit_hi, 4) if o.cend <= o.w(a) < o.fend and not o.w(a) & 3]
    seen = set(); dfun = {}
    def scan_jal(a, e):
        for x in range(a, e, 4):
            i = o.ins(x)
            if i.getOpcodeName() == 'jal':
                t = i.getInstrIndexAsVram()
                if o.cend <= t < o.fend and not t & 3: work.append(t)
    for a, e in list(funcs.items()): scan_jal(a, e)
    while work:
        t = work.pop()
        if t in seen: continue
        seen.add(t)
        end = flow_end(o, t, o.fend)
        if o.w(t) == 0 or end <= t: continue
        dfun[t] = end; scan_jal(t, end)
    funcs.update(dfun); info['data_funcs'] = len(dfun)
    return funcs, info

def target_text(o, t, own_funcs):
    if t < MAIN_END: return f'func_{t:08X}', 'main'
    if o.cstart <= t < o.fend and t in own_funcs: return o.sym(t), 'own'
    return None, 'other'

def emit_func(o, a, end, own_funcs, stats):
    labels = set(); lines = []; calls = set()
    for x in range(a, end, 4):
        i = o.ins(x)
        if i.isBranch() and not i.isJump(): labels.add(x + i.getBranchOffset())
        if i.getOpcodeName() == 'j' and a <= i.getInstrIndexAsVram() < end: labels.add(i.getInstrIndexAsVram())
    for x in range(a, end, 4):
        i = o.ins(x); name = i.getOpcodeName()
        if not i.isValid(): stats['invalid'] += 1
        if x in labels: lines.append(f'L{x:08X}:')
        txt = i.disassemble().replace('$', '')
        if '#' in txt and txt.split()[1:2] and txt.split()[1].startswith('0x'):
            txt = txt.split('#')[1].strip(); name = txt.split()[0]    # EE encodings: rabbitizer gives the decoded form as a comment
        parts = txt.split(None, 1); ops = parts[1] if len(parts) > 1 else ''
        if i.isBranch() and not i.isJump():
            t = x + i.getBranchOffset()
            ops = ', '.join([p.strip() for p in ops.split(',')[:-1]] + [f'L{t:08X}'])
        elif name in ('jal', 'j'):
            t = i.getInstrIndexAsVram()
            if name == 'j' and a <= t < end: ops = f'L{t:08X}'
            else:
                sym, kind = target_text(o, t, own_funcs)
                if sym: ops = sym; calls.add(sym)
                else:   # other region / unknown: computed call through dc_overlay_resolve (at is never live across a call)
                    stats['dyn_call'] += 1
                    lines.append(f'    lui at, 0x{t >> 16:X}'); lines.append(f'    addiu at, at, {t & 0xFFFF if not t & 0x8000 else (t & 0xFFFF) - 0x10000}')
                    ds = o.ins(x + 4); dtxt = ds.disassemble().replace('$', '').split(None, 1)
                    # delay slot first (jalr executes it before transfer): emit jalr then delay slot as MIPS does
                    lines.append('    jalr ra, at' if name == 'jal' else '    jalr ra, at')
                    # leave the delay slot to the regular loop; for `j` follow with the return after it (see below)
                    if name == 'j': stats['dyn_tail'] += 1
                    continue
        lines.append(f'    {name} {ops}'.rstrip())
    return lines, calls

def gen_overlay(o, funcs, stats):
    out = []
    for a in sorted(funcs):
        ln, calls = emit_func(o, a, funcs[a], funcs, stats)
        out.append((a, ln, calls))
    return out

def write_chunks(o, items, outdir):
    files = []
    for k in range(0, len(items), CHUNK):
        part = items[k:k + CHUNK]; fn = f'ovl_{o.name}_{k // CHUNK:03d}.cpp'
        calls = sorted({c for _, _, cs in part for c in cs} - {f'ovl_{o.name}_{a:08X}' for a, _, _ in part})
        t = [f'/* generated by ports/dreamcast/tools/overlays.py from {o.name}.BIN (MWo3 id {o.id}, load 0x{o.load:08X}) */']
        t += [f'extern "C" void {c}(void);' for c in calls]
        for a, ln, _ in part:
            t.append(f'extern "C" asm void {o.sym(a)}(void) {{'); t += ln; t.append('}')
        open(os.path.join(outdir, 'asm', fn), 'w').write('\n'.join(t) + '\n')
        files.append(fn)
    return files

def code_ptr_sets(mainset):
    return mainset

def main_starts(funcs_file):
    s = set()
    if funcs_file and os.path.exists(funcs_file): s |= {int(l, 16) for l in open(funcs_file) if l.strip()}
    inv = inventory()
    s |= {a for a, _ in inv['SLUS']}
    for off in range(FOFF, FOFF + 0x7A2C00, 4):
        w = struct.unpack_from('<I', ELF, off)[0]
        if w >> 26 == 3: s.add((w & 0x3FFFFFF) << 2)
    return {a for a in s if BASE <= a < 0x00600000}

def run_gen(args):
    bindir = os.path.expanduser(args.bin); out = args.out
    os.makedirs(os.path.join(out, 'asm'), exist_ok=True)
    inv = inventory(); mainset = main_starts(args.funcs)
    only = set(args.only.split(',')) if args.only else None
    man = {'overlays': {}}; roots = set(); tab = []
    ovls = [Ovl(n, bindir) for n in NAMES if not only or n in only]
    for o in ovls:
        funcs, info = discover(o, inv[o.name], mainset)
        stats = {'invalid': 0, 'dyn_call': 0, 'dyn_tail': 0}
        items = gen_overlay(o, funcs, stats)
        files = write_chunks(o, items, out)
        starts = set(funcs)
        for _, _, cs in items:
            roots |= {c for c in cs if c.startswith('func_')}
        # own-image patches: code pointers in the data part
        own = []
        incode = set()
        for fa, fe in funcs.items():
            if fa >= o.cend: incode |= set(range(fa, fe, 4))
        for a in range(o.cend, o.fend - 3, 4):
            if a in incode: continue
            w = o.w(a)
            if w in starts: own.append((a, w, 'o'))
            elif w in mainset: own.append((a, w, 'm')); roots.add(f'func_{w:08X}')
        # main-data patches: words in the original data window that are this overlay's function starts
        mp = []
        for a in range(0x00600000, BASE + 0x7A2C00, 4):
            w = mw(a)
            if w in starts: mp.append((a, w))
        sin = [(a, o.w(a)) for a in range(o.sinit_lo, o.sinit_hi, 4)]
        bad_sinit = [a for a, w in sin if w not in starts and w not in mainset]
        man['overlays'][o.name] = dict(id=o.id, load=o.load, text=o.text, data=o.data, bss=o.bss, sinit=[o.sinit_lo, o.sinit_hi],
                                       region=o.region, functions=len(funcs), swept=info['swept'], chunks=files,
                                       own_patches_ovl=sum(1 for p in own if p[2] == 'o'), own_patches_main=sum(1 for p in own if p[2] == 'm'),
                                       main_patches=len(mp), sinit_unknown=bad_sinit, data_funcs=info['data_funcs'], nested=info['nested'], **stats)
        tab.append((o, funcs, own, mp))
    json.dump(man, open(os.path.join(out, 'manifest.json'), 'w'), indent=1, sort_keys=True)
    open(os.path.join(out, 'roots.txt'), 'w').write(''.join(r + '\n' for r in sorted(roots)))
    write_tab(os.path.join(out, 'overlay_tab.c'), tab)
    return man, tab

def write_tab(path, tab):
    L = ['/* generated by ports/dreamcast/tools/overlays.py: overlay function / patch tables (consumed by dc_overlay.c) */',
         '#include <stdint.h>', '#include "dc_overlay.h"']
    for o, funcs, _, _ in tab:
        for a in sorted(funcs): L.append(f'extern void {o.sym(a)}(void);')
    for o, funcs, own, mp in tab:
        L.append(f'static const dc_ovl_fn fn_{o.name}[] = {{')
        L += [f'  {{0x{a:08X}u, {o.sym(a)}}},' for a in sorted(funcs)]
        L.append('};')
        L.append(f'static const dc_ovl_patch own_{o.name}[] = {{')
        L += [f'  {{0x{a:08X}u, 0x{w:08X}u, {1 if k == "o" else 0}}},' for a, w, k in own] or ['  {0, 0, 0}']
        L.append('};')
        L.append(f'static const dc_ovl_patch main_{o.name}[] = {{')
        L += [f'  {{0x{a:08X}u, 0x{w:08X}u, 1}},' for a, w in mp] or ['  {0, 0, 0}']
        L.append('};')
    L.append('const dc_ovl_desc dc_ovl_table[] = {')
    for o, funcs, own, mp in tab:
        L.append(f'  {{"{o.name}", {o.id}, 0x{o.load:08X}u, 0x{o.cstart:08X}u, 0x{o.cend:08X}u, 0x{o.fend:08X}u, '
                 f'fn_{o.name}, {len(funcs)}, own_{o.name}, {len(own)}, main_{o.name}, {len(mp)}}},')
    L.append('};')
    L.append(f'const unsigned dc_ovl_count = {len(tab)};')
    open(path, 'w').write('\n'.join(L) + '\n')

def run_build(args):
    man, tab = run_gen(args)
    out = args.out; os.makedirs(os.path.join(out, 'obj'), exist_ok=True); os.makedirs(os.path.join(out, 'c'), exist_ok=True)
    env = dict(os.environ)
    mainf = open(args.funcs).read() if args.funcs and os.path.exists(args.funcs) else ''
    for o, funcs, _, _ in tab:   # per-overlay function set: main functions + this overlay's own (constants naming)
        open(os.path.join(out, f'funcs_{o.name}.txt'), 'w').write(mainf + ''.join(f'{a:08X}\n' for a in sorted(funcs)))
    CXX = os.environ.get('KOS_CCPLUS', 'kos-c++')
    FLAGS = ['-c', '-O2', '-fno-exceptions', '-fno-rtti', '-fno-strict-aliasing', '-w', '-I' + os.path.join(REPO, 'include')]
    from concurrent.futures import ThreadPoolExecutor
    jobs = []
    for n, m in sorted(man['overlays'].items()):
        for fn in m['chunks']: jobs.append((n, fn))
    res = {}
    def one(job):
        n, fn = job; src = os.path.join(out, 'asm', fn); c = os.path.join(out, 'c', fn); obj = os.path.join(out, 'obj', fn[:-4] + '.o')
        if os.path.exists(obj) and os.path.getmtime(obj) > max(os.path.getmtime(src), os.path.getmtime(os.path.join(HERE, 'mips2c.py'))): return job, None
        e = dict(env); e['MIPS2C_OVL'] = n; e['MIPS2C_FUNCS'] = os.path.join(out, f'funcs_{n}.txt')
        r = subprocess.run(['python3', args.mips2c or os.path.join(HERE, 'mips2c.py'), src, c], capture_output=True, text=True, env=e)
        if r.returncode: return job, 'mips2c: ' + r.stderr.strip()[-200:]
        r = subprocess.run([CXX] + FLAGS + [c, '-o', obj], capture_output=True, text=True)
        if r.returncode:
            el = [l for l in r.stderr.splitlines() if 'error:' in l]
            return job, 'cc: ' + (el[0].split('error:', 1)[1].strip() if el else 'error')
        subprocess.run(['sh-elf-objcopy', '--remove-section=.ctors', '--remove-section=.init_array', obj])
        return job, None
    with ThreadPoolExecutor(args.jobs) as ex:
        for job, err in ex.map(one, jobs): res[job] = err
    fails = {j: e for j, e in res.items() if e}
    objs = [os.path.join(out, 'obj', fn[:-4] + '.o') for _, fn in jobs if not res[(_, fn)]]
    open(os.path.join(out, 'objs.list'), 'w').write(''.join(o + '\n' for o in objs))
    json.dump({f'{n}/{fn}': e for (n, fn), e in sorted(fails.items())}, open(os.path.join(out, 'fails.json'), 'w'), indent=1)
    und = set()   # main functions referenced by overlay code (jal targets, &func_X constants): roots for gamelink
    if objs:
        for l in subprocess.run(['sh-elf-nm', '-u'] + objs, capture_output=True, text=True).stdout.splitlines():
            if len(l.split()) == 2 and re.match(r'^_func_[0-9A-F]{8}$', l.split()[1]): und.add(l.split()[1][1:])
    roots = {l.strip() for l in open(os.path.join(out, 'roots.txt')) if l.strip()} | und
    open(os.path.join(out, 'roots.txt'), 'w').write(''.join(r + '\n' for r in sorted(roots)))
    print(f'overlay chunks {len(jobs)} ok {len(objs)} fail {len(fails)}')

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('cmd', choices=['gen', 'build'])
    ap.add_argument('--bin', default=os.environ.get('UNLEASHED_GAME', '~/Desktop/game') + '/PS2ROOT/BIN')
    ap.add_argument('--out', default=os.path.join(PORT, 'build', 'overlays')); ap.add_argument('--funcs')
    ap.add_argument('--only'); ap.add_argument('--mips2c'); ap.add_argument('--jobs', type=int, default=1)
    a = ap.parse_args()
    run_gen(a) if a.cmd == 'gen' else run_build(a)
    if a.cmd == 'gen': print(open(os.path.join(a.out, 'manifest.json')).read())

if __name__ == '__main__': main()
