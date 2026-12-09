#!/usr/bin/env python3
"""Build-time translation of the 11 MWo3 code overlays (PS2ROOT/BIN/*.BIN) into per-overlay SH-4 images.

MWo3 (all fields little endian; no relocations, addresses absolute):
  +00 'MWo3'  +04 id  +08 load address  +0C text size  +10 data size  +14 bss size
  +18/+1C static-initialiser table [lo,hi) (code pointers, run by func_00539FB0)  +20 name[32]; code at +0x40.
  File = 0x40 header + text + data, loaded verbatim at `load` (header included); bss follows and is zeroed
  by the loader (func_0053B870, replaced by dc_overlay_load). Regions: ENM_DAY/ENM_NIGH share 0x008CEA00,
  the nine boss overlays share 0x00983B00; one overlay is resident per region.

Loader path in the original (disassembly, SLUS_218.46): func_000E8C10 (stage setup) calls func_0053B870(path, buf) twice:
  0xE8C5C: path = {ENM_DAY, ENM_NIGH}.BIN [gp-0x7598 table, day/night flag from func_000E7D50], buf = func_000E8D90(1);
  0xE8D14: path = boss .BIN [table 0x754640, index from the stage id func_000E7490], buf = func_000E8D90(2).
func_0053B870: n = func_0053B900(path, buf) (open/lseek/read/close: header + text + data at `load`); n <= 0 -> 0;
FlushCache(0), FlushCache(2); memset(buf + n, 0, bss); func_00539FB0(hdr[+0x18], hdr[+0x1C], 0, 0) (static init table).
On the Dreamcast func_0053B870 is src/platform/dc_overlay.c dc_overlay_load (src/game/sdk_map.txt): the same steps, plus
the overlay's SH-4 image (BIN/<NAME>.SH4, this tool) loaded, relocated and attached between the read and the init.

Every overlay function is translated from the BIN (MIPS -> mips2c -> SH-4, as gamelink's bin2asm path) under its address
name func_XXXXXXXX; each overlay links into its own image against the main ELF's symbols (absolute), so the main image
holds no overlay code. Image 'DCO1' (little endian): 2048-byte header {magic, MWo3 id, load, blob size, bss size, reloc
count, reloc offset, blob sum32, name[16]}, the blob (descriptor dc_ovl_desc first, then code/rodata/data; linked at 0),
then reloc offsets (u32 words of the blob that hold blob-internal addresses: add the load address). The relocations are
found by linking twice (bases 0 and DELTA) and comparing: every differing word must differ by exactly DELTA.

usage: overlays.py gen   [--out DIR] [--only NAME,..]   asm chunks + manifest.json + roots.txt
       overlays.py build [--out DIR] [--funcs F] [--masks F] [--jobs N] [--only ..]   gen, then mips2c + gamelink's
                         compile command -> DIR/obj (content-keyed), DIR/objs_<NAME>.list
       overlays.py image --elf MAIN_ELF [--out DIR] [--disc DIR] [--only ..]   per overlay: descriptor + link x2 against
                         MAIN_ELF -> DIR/img/<NAME>.SH4; with --disc: DISC/BIN/<NAME>.SH4 + the original <NAME>.BIN
       overlays.py roots [--out DIR]    main functions overlay code references (gamelink roots: src/game/overlay_roots.txt)
Needs ~/src/venv python (rabbitizer). Output is deterministic. Original BINs: $UNLEASHED_GAME/PS2ROOT/BIN (~/Desktop/game)."""
import argparse, bisect, hashlib, json, os, re, shutil, struct, subprocess, sys
import rabbitizer as rz

HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(HERE); REPO = os.path.dirname(os.path.dirname(PORT))
ELF = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
BASE, FOFF = 0x000D0000, 0x200
MAIN_END = 0x008CEA00                 # first overlay region (end of main bss)
REGIONS = {0x008CEA00: 0x00983B00, 0x00983B00: 0x009A6980}   # region start -> end
NAMES = ['ENM_DAY', 'ENM_NIGH', 'BEETLE', 'PHOENIX', 'MORAY', 'RAYBIRD', 'LANCER', 'DRAGOON', 'GAIA_2ND', 'GAIA_1ST', 'KEEPER']
CHUNK = 40                            # functions per generated unit (compile time/memory)
DELTA = 0x10000000                    # second link base (relocation discovery)
DCO_MAGIC, DCO_HDR = 0x314F4344, 2048 # 'DCO1'; header padded to one GD-ROM sector (blob read straight by DMA)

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
    def sym(s, a): return f'func_{a:08X}'   # own image: the address name mips2c's constant folding (FUNCS) emits

def inventory():
    inv = {}
    for l in open(os.path.join(REPO, 'analysis', 'functions', 'inventory.tsv')).read().splitlines()[1:]:
        c = l.split('\t')
        if c[0].startswith('PS2ROOT/BIN/'): inv.setdefault(c[0][12:-4], []).append((int(c[1], 16), int(c[2])))
        elif c[0] == 'SLUS_218.46': inv.setdefault('SLUS', []).append((int(c[1], 16), int(c[2])))
    return inv

def is_ra(i): return i.getOpcodeName() == 'jr' and i.disassemble().split()[-1] in ('$ra', 'ra')

def main_calls():
    """jal / j targets in the overlay regions from the main text [0x0D0000, 0x6FF1E4)"""
    s = set()
    for off in range(FOFF, FOFF + 0x006FF1E4 - BASE, 4):
        w = struct.unpack_from('<I', ELF, off)[0]
        if w >> 26 in (2, 3):
            t = (w & 0x3FFFFFF) << 2
            if MAIN_END <= t < 0x009A6980: s.add(t)
    return s
MAIN_CALLS = main_calls()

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

CALLEE_SAVED = {16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30}
def formed_targets(o):
    """own-text addresses the overlay's code forms: lui r, hi .. addiu/ori r', r, lo (register-tracked, the pair need
    not be adjacent; a write of r or a call (caller-saved r) drops it). Same constant rule as tools/mips2c.py folding."""
    sys.path.insert(0, HERE)
    from gamelink import mips_dest
    hi = {}; out = set()
    for a in range(o.cstart, o.cend, 4):
        w = o.w(a); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
        if op == 0x0F: hi[rt] = imm << 16; continue
        if op in (0x09, 0x0D) and rs in hi:
            c = (hi[rs] + (imm if op == 0x0D else (imm - 0x10000 if imm & 0x8000 else imm))) & 0xFFFFFFFF
            if o.cstart <= c < o.cend and not c & 3: out.add(c)
        if op == 0x03 or (op == 0 and w & 0x3F == 0x09): hi = {r: v for r, v in hi.items() if r in CALLEE_SAVED}
        hi.pop(mips_dest(w), None)
    return out

def pointer_words(o):
    """words of the overlay's data part and of the main data window [0x6FF200, ..) (vtables of overlay classes) that point
    into its text"""
    out = {o.w(a) for a in range(o.cend, o.fend - 3, 4) if o.cstart <= o.w(a) < o.cend}
    out |= {mw(a) for a in range(0x006FF200, BASE + 0x7A2C00, 4) if o.cstart <= mw(a) < o.cend}   # main data, not text
    return out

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
    # main-code jal / j targets (resolved by dc_overlay_resolve at run time). One main target serves one overlay of the
    # region (ENM_DAY and ENM_NIGH share 0x008CEA00): in another overlay the same address can be mid-function (b19:
    # 0x91A810 / 0x923280 are ENM_NIGH starts, inside ENM_DAY functions, where a nested copy branches back before its
    # start). A main target is an entry here only after a function end (jr / j + delay slot, nop padding skipped).
    def boundary(t):
        p = t - 4
        while p > t - 36 and p >= o.cstart and o.w(p) == 0: p -= 4
        term = lambda x: x >> 26 == 2 or (x >> 26 == 0 and x & 0x3F == 8 and not (x >> 11) & 0x3FF)
        return p < o.cstart or (term(o.w(p)) and t >= p + 8) or (p - 4 >= o.cstart and term(o.w(p - 4)))
    main_t = {t for t in MAIN_CALLS if inside(t)}
    jal_t |= {t for t in main_t if boundary(t)}
    # entries reached only through a pointer: own-text addresses the overlay's code forms (lui + addiu/ori) and code
    # pointers in its data part / the main data window that open a frame (`addiu sp, sp, -N`: never a case label), after
    # a function end. The linear sweep runs through an indirect tail-call stub (`lw v0, 0(a1); jr v0` is no `jr ra`),
    # so the function behind it was inside the stub's extent and missing from fn_tab (b28 0x3C: ENM_NIGH 0x8E6690,
    # formed 170 times, `computed call to overlay code 008e6690, not resident`; the same stub + function in every
    # overlay; ENM_DAY 0x8D9500 behind `jr t9`, reached from its data only)
    opens = lambda t: o.w(t) >> 16 == 0x27BD and o.w(t) & 0x8000
    ptr_t = formed_targets(o) | {t for t in pointer_words(o) if inside(t) and opens(t)}
    jal_t |= {t for t in ptr_t if inside(t) and boundary(t)}
    hard = sorted(jal_t)   # pointer words may be jump-table case labels (mid-function): never entry evidence by themselves
    invset = {x for x, _ in inv}; funcs = {}; info = {'swept': 0, 'nested': 0, 'data_funcs': 0,
                                                       'main_targets_mid': sorted(main_t - jal_t)}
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
        calls = sorted({c for _, _, cs in part for c in cs} - {o.sym(a) for a, _, _ in part})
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
        for _, _, cs in items:   # main functions only (own functions are named func_X too, o.sym)
            roots |= {c for c in cs if c.startswith('func_') and int(c[5:], 16) < MAIN_END}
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
                                       region=o.region, functions=len(funcs), swept=info['swept'], chunks=files, main_mid=info['main_targets_mid'],
                                       own_patches_ovl=sum(1 for p in own if p[2] == 'o'), own_patches_main=sum(1 for p in own if p[2] == 'm'),
                                       main_patches=len(mp), sinit_unknown=bad_sinit, data_funcs=info['data_funcs'], nested=info['nested'], **stats)
        tab.append((o, funcs, own, mp))
    json.dump(man, open(os.path.join(out, 'manifest.json'), 'w'), indent=1, sort_keys=True)
    open(os.path.join(out, 'roots.txt'), 'w').write(''.join(r + '\n' for r in sorted(roots)))
    for o, funcs, own, mp in tab:
        write_tab(os.path.join(out, f'tab_{o.name}.c'), o, funcs, own, mp)
        open(os.path.join(out, f'fn_{o.name}.txt'), 'w').write(''.join(f'{a:08X}\n' for a in sorted(funcs)))
    return man, tab

def write_tab(path, o, funcs, own, mp):
    """the image descriptor (first in the blob): function table sorted by PS2 address, code-pointer patches"""
    L = [f'/* generated by ports/dreamcast/tools/overlays.py: SH-4 image descriptor of {o.name} (src/platform/dc_overlay.c) */',
         '#include <stdint.h>', '#include "dc_overlay.h"']
    for a in sorted(funcs): L.append(f'extern void {o.sym(a)}(void);')
    L.append('static const dc_ovl_fn fn_tab[] = {')
    L += [f'  {{0x{a:08X}u, {o.sym(a)}}},' for a in sorted(funcs)]
    L.append('};')
    L.append('static const dc_ovl_patch own_tab[] = {')
    L += [f'  {{0x{a:08X}u, 0x{w:08X}u, {1 if k == "o" else 0}}},' for a, w, k in own] or ['  {0, 0, 0}']
    L.append('};')
    L.append('static const dc_ovl_patch main_tab[] = {')
    L += [f'  {{0x{a:08X}u, 0x{w:08X}u, 1}},' for a, w in mp] or ['  {0, 0, 0}']
    L.append('};')
    L.append('const dc_ovl_desc dc_ovl_image __attribute__((section(".dco_desc"))) = {')
    L.append(f'  "{o.name}", {o.id}, 0x{o.load:08X}u, 0x{o.cstart:08X}u, 0x{o.cend:08X}u, 0x{o.fend:08X}u, '
             f'fn_tab, {len(funcs)}, own_tab, {len(own)}, main_tab, {len(mp)}}};')
    open(path, 'w').write('\n'.join(L) + '\n')

def gl_cmd():
    """gamelink's compile command for mips2c units (same flags, so the overlay code is built like translated main code)"""
    sys.path.insert(0, HERE)
    import gamelink as GL
    return GL.CXX, GL.FLAGS + list(getattr(GL, 'M2C_FLAGS', []))

DEF_RE = re.compile(r'^(extern "C" [^\n{;]*\bfunc_[0-9A-F]{8}\([^\n]*\)) \{$', re.M)
def fwd_decls(txt):
    """Prototypes of every function a chunk defines, before the first definition: mips2c declares callees defined in
    other files only (one function per unit in the main link), so a call to a later function of the same chunk fails."""
    defs = DEF_RE.findall(txt)
    if len(defs) < 2: return txt
    i = txt.index(defs[0] + ' {')
    return txt[:i] + ''.join(d + ';\n' for d in defs) + txt[i:]

def run_build(args):
    man, tab = run_gen(args)
    out = args.out; os.makedirs(os.path.join(out, 'obj'), exist_ok=True); os.makedirs(os.path.join(out, 'c'), exist_ok=True)
    mainf = open(args.funcs).read() if args.funcs and os.path.exists(args.funcs) else ''
    for o, funcs, _, _ in tab:   # per-overlay function set: main functions + this overlay's own (constant folding)
        open(os.path.join(out, f'funcs_{o.name}.txt'), 'w').write(mainf + ''.join(f'{a:08X}\n' for a in sorted(funcs)))
    CXX, FLAGS = gl_cmd()
    env = dict(os.environ)
    env.setdefault('MIPS2C_TRACE', '1'); env.setdefault('MIPS2C_ARGSP', 'sel')   # gamelink's defaults (Makefile TRACE / ARGSP)
    if args.masks: env['MIPS2C_MASKS'] = os.path.abspath(args.masks)
    m2c = args.mips2c or os.path.join(HERE, 'mips2c.py')
    from concurrent.futures import ThreadPoolExecutor
    jobs = [(n, fn) for n, m in sorted(man['overlays'].items()) for fn in m['chunks']]
    def one(job):
        n, fn = job; src = os.path.join(out, 'asm', fn); c = os.path.join(out, 'c', fn); obj = os.path.join(out, 'obj', fn[:-4] + '.o')
        e = dict(env); e['MIPS2C_FUNCS'] = os.path.abspath(os.path.join(out, f'funcs_{n}.txt'))
        r = subprocess.run([sys.executable, m2c, src, c + '.new'], capture_output=True, text=True, env=e)
        if r.returncode: return job, 'mips2c: ' + r.stderr.strip()[-200:]
        t = open(c + '.new').read(); t2 = fwd_decls(t)
        if t2 != t: open(c + '.new', 'w').write(t2)
        cmd = [CXX] + FLAGS + [c, '-o', obj]
        key = hashlib.sha1(('\0'.join(cmd) + '\0').encode() + open(c + '.new', 'rb').read()).hexdigest()
        if os.path.exists(obj) and os.path.exists(obj + '.key') and open(obj + '.key').read() == key:
            os.remove(c + '.new'); return job, None          # same C text, same command: cached object
        os.replace(c + '.new', c)
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode:
            el = [l for l in r.stderr.splitlines() if 'error:' in l]
            return job, 'cc: ' + (el[0].split('error:', 1)[1].strip() if el else 'error')
        subprocess.run(['sh-elf-objcopy', '--remove-section=.ctors', '--remove-section=.init_array', obj])
        open(obj + '.key', 'w').write(key)
        return job, None
    res = {}
    with ThreadPoolExecutor(args.jobs) as ex:
        for job, err in ex.map(one, jobs): res[job] = err
    fails = {j: e for j, e in res.items() if e}
    for n in sorted(man['overlays']):
        objs = [os.path.join(out, 'obj', fn[:-4] + '.o') for (n2, fn) in jobs if n2 == n and not res[(n2, fn)]]
        open(os.path.join(out, f'objs_{n}.list'), 'w').write(''.join(o + '\n' for o in objs))
    json.dump({f'{n}/{fn}': e for (n, fn), e in sorted(fails.items())}, open(os.path.join(out, 'fails.json'), 'w'), indent=1)
    und = set()   # main functions the translated code names (jal targets, folded &func_X constants): gamelink roots
    for n in sorted(man['overlays']):
        objs = [l.strip() for l in open(os.path.join(out, f'objs_{n}.list')) if l.strip()]
        own = {f'func_{a}' for a in open(os.path.join(out, f'fn_{n}.txt')).read().split()}
        if objs:
            for f in nm_syms(objs[0], '-u') if len(objs) == 1 else [l.split() for l in subprocess.run(['sh-elf-nm', '-u'] + objs,
                                                                     capture_output=True, text=True).stdout.splitlines()]:
                if len(f) == 2 and re.fullmatch(r'_func_[0-9A-F]{8}', f[1]) and f[1][1:] not in own and int(f[1][6:], 16) < MAIN_END: und.add(f[1][1:])
    roots = {l.strip() for l in open(os.path.join(out, 'roots.txt')) if l.strip()} | und
    open(os.path.join(out, 'roots.txt'), 'w').write(''.join(r + '\n' for r in sorted(roots)))
    print(f'overlays: {len(jobs)} chunks, {len(jobs) - len(fails)} ok, {len(fails)} failed; {len(roots)} main functions named')
    if fails: raise SystemExit('overlays: translation failures (fails.json): ' + ', '.join(sorted(f'{n}/{fn}' for n, fn in fails)[:5]))

LDS = """/* generated by tools/overlays.py: one overlay image, linked at BASE (descriptor first) */
SECTIONS {
  . = %s;
  .dco : {
    KEEP(*(.dco_desc))
    *(.text .text.*)
    *(.rodata .rodata.*)
    *(.data .data.*)
    . = ALIGN(32);
  }
  .dcobss (NOLOAD) : { __dco_bss_start = .; *(.bss .bss.* COMMON) . = ALIGN(32); __dco_bss_end = .; }
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.debug*) *(.ctors) *(.dtors) *(.init_array) *(.fini_array) }
}
"""

def nm_syms(path, flag=None):
    r = subprocess.run(['sh-elf-nm'] + ([flag] if flag else []) + [path], capture_output=True, text=True, check=True).stdout
    return [l.split() for l in r.splitlines() if l.strip()]

def game_funcs_map(elf):
    """PS2 address -> SH-4 address of every linked game function, from the main ELF's own game_funcs table (gamelink
    fnptr.c). A function linked under a config/symbols.txt name (e.g. 0xDBD90 = NNObject_Destruct) has no func_X
    symbol, but overlay code names it func_X."""
    sy = {f[2]: int(f[0], 16) for f in nm_syms(elf) if len(f) == 3}
    if '_game_funcs' not in sy: return {}
    secs = []
    for l in subprocess.run(['sh-elf-readelf', '-S', '-W', elf], capture_output=True, text=True, check=True).stdout.splitlines():
        m = re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+PROGBITS\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', l)
        if m: secs.append((int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16)))
    raw = open(elf, 'rb').read()
    def rd(a, n):
        for va, off, sz in secs:
            if va <= a and a + n <= va + sz: return raw[off + a - va:off + a - va + n]
        raise SystemExit(f'overlays: {elf}: 0x{a:08X} not in a PROGBITS section')
    cnt = struct.unpack('<I', rd(sy['_game_funcs_count'], 4))[0]
    w = struct.unpack_from(f'<{2 * cnt}I', rd(sy['_game_funcs'], 8 * cnt))
    return dict(zip(w[0::2], w[1::2]))

def run_image(args):
    """per overlay: descriptor + objects + libgcc linked twice -> DCO1 image (main symbols absolute from --elf)"""
    out = args.out; img = os.path.join(out, 'img'); os.makedirs(img, exist_ok=True)
    man = json.load(open(os.path.join(out, 'manifest.json')))['overlays']
    only = set(args.only.split(',')) if args.only else None
    main = {}
    for f in sorted(nm_syms(args.elf), key=lambda f: len(f) == 3 and f[1].islower()):   # global definitions first
        if len(f) == 3 and f[1] in 'TtDdBbRrWwVvA': main.setdefault(f[2], int(f[0], 16))   # (absolute in the image link)
    for a, sh in game_funcs_map(args.elf).items(): main.setdefault(f'_func_{a:08X}', sh)   # functions linked under a name
    plat = os.path.join(PORT, 'src', 'platform'); rep = {}
    gcc = ['sh-elf-gcc', '-m4-single', '-ml']
    for n in sorted(man):
        if only and n not in only: continue
        m = man[n]; objs = [l.strip() for l in open(os.path.join(out, f'objs_{n}.list')) if l.strip()]
        if len(objs) != len(m['chunks']): raise SystemExit(f'overlays: {n}: {len(m["chunks"]) - len(objs)} chunks without an object')
        tabo = os.path.join(img, f'tab_{n}.o')
        subprocess.run(['kos-cc', '-O2', '-I' + plat, '-c', os.path.join(out, f'tab_{n}.c'), '-o', tabo], check=True)
        defs, und = set(), set()
        for o in objs + [tabo]:
            for f in nm_syms(o):
                if len(f) == 2 and f[0] == 'U': und.add(f[1])
                elif len(f) == 3 and f[1] in 'TDBRCVW': defs.add(f[2])
        need = sorted(und - defs)
        have = [s for s in need if s in main]; miss = [s for s in need if s not in main]
        # libgcc / libc helpers the main ELF does not hold come from libgcc in the image; others: named trap stubs
        lib = subprocess.run(gcc + ['-print-libgcc-file-name'], capture_output=True, text=True).stdout.strip()
        libdefs = {f[2] for f in nm_syms(lib) if len(f) == 3 and f[1] in 'TDR'}
        trap = [s for s in miss if s not in libdefs]
        with open(os.path.join(img, f'main_{n}.ld'), 'w') as f:
            f.write(''.join(f'{s} = 0x{main[s]:08X};\n' for s in have))
        st = os.path.join(img, f'traps_{n}.c')
        with open(st, 'w') as f:   # main functions the overlay calls that the main link does not hold (gamelink roots)
            f.write('void dc_ovl_missing(const char *);\n' + ''.join(
                f'void t_{k}(void) __asm__("{s}");\nvoid t_{k}(void) {{ dc_ovl_missing("{s[1:]}"); }}\n' for k, s in enumerate(trap)))
        sto = st[:-2] + '.o'
        subprocess.run(['kos-cc', '-O2', '-c', st, '-o', sto], check=True)
        if trap and '_dc_ovl_missing' not in main: raise SystemExit(f'overlays: {n}: main ELF has no dc_ovl_missing')
        if trap:
            with open(os.path.join(img, f'main_{n}.ld'), 'a') as f: f.write(f'_dc_ovl_missing = 0x{main["_dc_ovl_missing"]:08X};\n')
        blobs = []
        for base in (0, DELTA):
            lds = os.path.join(img, f'ovl_{base:08X}.ld'); open(lds, 'w').write(LDS % f'0x{base:08X}')
            elf = os.path.join(img, f'{n}_{base:08X}.elf')
            r = subprocess.run(gcc + ['-nostdlib', '-nostartfiles', '-Wl,--gc-sections', '-Wl,-T,' + lds, '-o', elf] + objs
                               + [tabo, sto, os.path.join(img, f'main_{n}.ld'), '-lgcc'], capture_output=True, text=True)
            if r.returncode: raise SystemExit(f'overlays: {n}: link failed: {r.stderr[-800:]}')
            subprocess.run(['sh-elf-objcopy', '-O', 'binary', '-j', '.dco', elf, elf + '.bin'], check=True)
            sy = {f[2]: int(f[0], 16) for f in nm_syms(elf) if len(f) == 3}
            blobs.append((open(elf + '.bin', 'rb').read(), sy))
        (b0, s0), (b1, s1) = blobs
        if len(b0) != len(b1) or s0['_dc_ovl_image'] != 0 or s1['_dc_ovl_image'] != DELTA:
            raise SystemExit(f'overlays: {n}: the two links differ in layout')
        rel = []
        for k in range(0, len(b0), 4):
            w0, w1 = struct.unpack_from('<I', b0, k)[0], struct.unpack_from('<I', b1, k)[0]
            if w0 == w1: continue
            if (w1 - w0) & 0xFFFFFFFF != DELTA: raise SystemExit(f'overlays: {n}: word +0x{k:X} differs by 0x{(w1 - w0) & 0xFFFFFFFF:X}, not a 32-bit address')
            rel.append(k)
        bss = s0['__dco_bss_end'] - s0['__dco_bss_start']
        sum32 = sum(struct.unpack_from(f'<{len(b0) // 4}I', b0)) & 0xFFFFFFFF
        hdr = struct.pack('<8I16s', DCO_MAGIC, m['id'], m['load'], len(b0), bss, len(rel), DCO_HDR + len(b0), sum32, n.encode())
        data = hdr.ljust(DCO_HDR, b'\0') + b0 + struct.pack(f'<{len(rel)}I', *rel)
        dst = os.path.join(img, n + '.SH4')
        if not os.path.exists(dst) or open(dst, 'rb').read() != data: open(dst, 'wb').write(data)
        sizes = subprocess.run(['sh-elf-size', '-A', os.path.join(img, f'{n}_00000000.elf')], capture_output=True, text=True).stdout
        other = [l.split()[0] for l in sizes.splitlines()[2:] if l.split() and l.split()[0].startswith('.')
                 and l.split()[0] not in ('.dco', '.dcobss') and int(l.split()[1]) and not l.split()[0].startswith(('.debug', '.comment'))]
        if other: raise SystemExit(f'overlays: {n}: sections outside the image layout: {other}')
        rep[n] = dict(blob=len(b0), bss=bss, relocs=len(rel), functions=m['functions'], main_syms=len(have),
                      libgcc=sorted(s for s in miss if s in libdefs), traps=sorted(trap), mips_text=m['text'])
        print(f'overlay {n}: SH-4 image {len(b0)} B + bss {bss} B ({len(b0) / max(1, m["text"]):.2f}x the MIPS text {m["text"]} B), '
              f'{m["functions"]} functions, {len(rel)} relocations, {len(have)} main symbols, {len(trap)} trap stubs')
        if args.disc:
            d = os.path.join(args.disc, 'BIN'); os.makedirs(d, exist_ok=True)
            for src, nm_ in ((dst, n + '.SH4'), (os.path.join(os.path.expanduser(args.bin), n + '.BIN'), n + '.BIN')):
                to = os.path.join(d, nm_)
                if not os.path.exists(to) or open(to, 'rb').read() != open(src, 'rb').read(): shutil.copyfile(src, to)
    json.dump(rep, open(os.path.join(img, 'images.json'), 'w'), indent=1, sort_keys=True)
    traps = {n: r['traps'] for n, r in rep.items() if r['traps']}
    if traps and not args.allow_traps:
        raise SystemExit('overlays: main symbols missing from the main ELF (add them to src/game/overlay_roots.txt): '
                         + '; '.join(f'{n}: {", ".join(t[:6])}' for n, t in traps.items()))

def run_roots(args):
    """roots.txt of the last build (jal targets + own-data words + names the translated objects leave undefined)"""
    print(open(os.path.join(args.out, 'roots.txt')).read(), end='')

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('cmd', choices=['gen', 'build', 'image', 'roots'])
    ap.add_argument('--bin', default=os.environ.get('UNLEASHED_GAME', '~/Desktop/game') + '/PS2ROOT/BIN')
    ap.add_argument('--out', default=os.path.join(PORT, 'build', 'overlays')); ap.add_argument('--funcs'); ap.add_argument('--masks')
    ap.add_argument('--only'); ap.add_argument('--mips2c'); ap.add_argument('--jobs', type=int, default=1)
    ap.add_argument('--elf'); ap.add_argument('--disc'); ap.add_argument('--allow-traps', action='store_true')
    a = ap.parse_args()
    {'gen': run_gen, 'build': run_build, 'image': run_image, 'roots': run_roots}[a.cmd](a)
    if a.cmd == 'gen': print(open(os.path.join(a.out, 'manifest.json')).read())

if __name__ == '__main__': main()
