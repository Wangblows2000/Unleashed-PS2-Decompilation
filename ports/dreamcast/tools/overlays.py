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
the overlay's SH-4 image (BIN/<NAME>.SH4, this tool) attached between the read and the init (demand-paged code).

Every overlay function is translated from the BIN (MIPS -> mips2c -> SH-4, as gamelink's bin2asm path) under its address
name func_XXXXXXXX; each overlay links into its own image against the main ELF's symbols (absolute), so the main image
holds no overlay code. Each image is linked at its own fixed window (WIN, inside src/platform/dc_overlay.h DC_OVL_VA) and
is read-only code + constants, demand-paged by dc_overlay.c through dc_vmem: no run-time relocation, no resident image.
Image 'DCO4' (little endian; struct dc_ovl_hdr): sector 0 = header {magic, MWo3 id, load, window va, code size, pages,
cstart, cend, fend, function count + offset, own / main code-pointer counts + offsets, unresolved, main ELF stamp
(&dc_ovl_missing, game_funcs_count), hot block bytes, code offset, name[16], sum32 per 64 KiB page}; then the tables, every value fixed here: functions
{PS2, SH-4} sorted, own-data words {at, SH-4 value}, main-data words {at, SH-4 value, PS2 value}; then the code (page k at
byte code offset + 64 KiB k). Build-time proofs (image fails otherwise): no overlay function is reached with interrupts
masked or from an emulated interrupt handler (tests/mem/pinned.py overlay contexts: a page fault there cannot block),
and the MIPS text is never read (text_never_read: dc_overlay.c gives its whole pages back after attach).

usage: overlays.py gen   [--out DIR] [--only NAME,..]   asm chunks + manifest.json + roots.txt
       overlays.py build [--out DIR] [--funcs F] [--masks F] [--jobs N] [--only ..]   gen, then mips2c + gamelink's
                         compile command -> DIR/obj (content-keyed), DIR/objs_<NAME>.list
       overlays.py image --elf MAIN_ELF [--out DIR] [--disc DIR] [--only ..]   per overlay: proofs, link at its window
                         against MAIN_ELF -> DIR/img/<NAME>.SH4 (+ <NAME>.elf, symbols at their run-time addresses);
                         with --disc: DISC/BIN/<NAME>.SH4 + the original <NAME>.BIN
       overlays.py roots [--out DIR]    main functions overlay code references (gamelink roots: src/game/overlay_roots.txt)
       overlays.py hot [--out DIR] SERIAL...   PROF samples in the overlay windows -> src/platform/dc_overlay_hot.txt
Needs ~/src/venv python (rabbitizer). Output is deterministic. Original BINs: $UNLEASHED_GAME/PS2ROOT/BIN (~/Desktop/game)."""
import argparse, bisect, hashlib, json, os, re, shutil, struct, subprocess, sys
from collections import defaultdict
import rabbitizer as rz

HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(HERE); REPO = os.path.dirname(os.path.dirname(PORT))
ELF = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
BASE, FOFF = 0x000D0000, 0x200
MAIN_END = 0x008CEA00                 # first overlay region (end of main bss)
REGIONS = {0x008CEA00: 0x00983B00, 0x00983B00: 0x009A6980}   # region start -> end
NAMES = ['ENM_DAY', 'ENM_NIGH', 'BEETLE', 'PHOENIX', 'MORAY', 'RAYBIRD', 'LANCER', 'DRAGOON', 'GAIA_2ND', 'GAIA_1ST', 'KEEPER']
CHUNK = 40                            # functions per generated unit (compile time/memory)
DCO_HDR = 2048                        # image header padded to one GD-ROM sector (pages read straight by DMA)
MAIN_TEXT_END = 0x006FF1E4            # end of the original main text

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
    for o, funcs, own, mp in tab:   # function set, extents (tests/mem/pinned.py contexts), code-pointer words (image tables)
        open(os.path.join(out, f'fn_{o.name}.txt'), 'w').write(''.join(f'{a:08X}\n' for a in sorted(funcs)))
        open(os.path.join(out, f'ext_{o.name}.txt'), 'w').write(''.join(f'{a:08X} {funcs[a]:08X}\n' for a in sorted(funcs)))
        json.dump({'own': own, 'main': mp}, open(os.path.join(out, f'patches_{o.name}.json'), 'w'))
    return man, tab

def gl_cmd():
    """gamelink's compile command for mips2c units (same flags, so the overlay code is built like translated main code);
    no tail calls: a chunk holds many functions, some with stack parameters (gamelink.STACK_PARAM_RX)"""
    sys.path.insert(0, HERE)
    import gamelink as GL
    return GL.CXX, GL.FLAGS + list(getattr(GL, 'M2C_FLAGS', [])) + ['-fno-optimize-sibling-calls']

DEF_RE = re.compile(r'^(extern "C" [^\n{;]*\bfunc_[0-9A-F]{8}\([^\n]*\)) \{$', re.M)
def fwd_decls(txt):
    """Prototypes of every function a chunk defines, before the first definition: mips2c declares callees defined in
    other files only (one function per unit in the main link), so a call to a later function of the same chunk fails."""
    defs = DEF_RE.findall(txt)
    if len(defs) < 2: return txt
    i = txt.index(defs[0] + ' {')
    return txt[:i] + ''.join(d + ';\n' for d in defs) + txt[i:]

_FN = [None]
def m2c_chunk(m2c, funcs, src, dst):
    """in a worker process: mips2c with this overlay's function set -> error text or ''. (A Python process for each of the 218
    chunks spent most of its time loading the tables.)"""
    if _FN[0] is None: sys.path.insert(0, os.path.dirname(os.path.abspath(m2c)))
    import mips2c
    if _FN[0] != funcs: os.environ['MIPS2C_FUNCS'] = _FN[0] = funcs; mips2c.load_tables()
    rc, msg = mips2c.pool_job(src, dst); return msg or 'failed' if rc else ''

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
    from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
    import multiprocessing
    os.environ.update(env)   # mips2c reads it in the workers
    m2p = ProcessPoolExecutor(args.jobs, mp_context=multiprocessing.get_context('spawn'))
    jobs = [(n, fn) for n, m in sorted(man['overlays'].items()) for fn in m['chunks']]
    def one(job):
        n, fn = job; src = os.path.join(out, 'asm', fn); c = os.path.join(out, 'c', fn); obj = os.path.join(out, 'obj', fn[:-4] + '.o')
        if err := m2p.submit(m2c_chunk, m2c, os.path.abspath(os.path.join(out, f'funcs_{n}.txt')), src, c + '.new').result(): return job, 'mips2c: ' + err[-200:]
        t = open(c + '.new').read(); t2 = fwd_decls(t)
        if t2 != t: open(c + '.new', 'w').write(t2)
        cmd = [CXX] + FLAGS + ['-ffunction-sections', c, '-o', obj]   # one section per function: image link order (HOT)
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
    m2p.shutdown()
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

LDS = """/* generated by tools/overlays.py: one overlay image, linked at its paged window (read-only code + constants);
   every function section in an explicit order: the hot functions (HOT, with their direct callees) and the libgcc helpers
   first, so the code a game update runs shares as few pages as possible; ALIGN(0x10000) before a function that would
   otherwise cross a 64 KiB page (no function spans two demand-paged frames) */
SECTIONS {
  . = %s;
  .dco : {
%s
    *(.rodata .rodata.*)
    . = ALIGN(32);
  }
  .dcodata : { *(.data .data.* .sdata .sdata.*) }
  .dcobss (NOLOAD) : { *(.bss .bss.* .sbss .sbss.* COMMON) }
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.debug*) *(.ctors) *(.dtors) *(.init_array) *(.fini_array) }
}
"""
# Hot overlay functions (src/platform/dc_overlay_hot.txt, `overlays.py hot`): PROF samples of gameplay runs (pc / pr in
# a window -> function of the image ELF); the image link places them at the start of the window, then what plays run now and
# then, what only loads run, and the direct callees of all these inside the overlay (static MIPS jal closure) no log saw. The
# number says which: N > 0 samples of code that runs all the time, -N seen in N plays but not all the time (a class's first
# spawn, a battle's start), 0 seen only outside the plays. The hot block (pinned frames) ends with the first kind; the others
# only have to share few pages: each page is a read from the disc (150 ms and more) at its first use.
HOT = os.path.join(PORT, 'src', 'platform', 'dc_overlay_hot.txt')
ORDER = os.path.join(PORT, 'src', 'platform', 'dc_overlay_order.txt')   # what stands behind the hot functions (ovl_order.py)
def read_hot():
    out = {}
    if os.path.exists(HOT):
        for l in open(HOT):
            f = l.split('#')[0].split()
            if len(f) >= 2: out.setdefault(f[0], {})[int(f[1], 16)] = int(f[2]) if len(f) > 2 else 1
    return out
def read_order(name):
    """[addresses]: the functions behind the hot list in the order of dc_overlay_order.txt (tools/ovl_order.py); empty: link order"""
    if not os.path.exists(ORDER): return []
    return [int(x, 16) for l in open(ORDER) if l.split('#')[0].split()[:1] == [name] for x in l.split('#')[0].split()[1:]]
def fn_sections(objs):
    """function sections (.text.<name>, -ffunction-sections) of the overlay objects, in link order"""
    out = []
    for x in objs:
        for l in subprocess.run(['sh-elf-objdump', '-h', x], capture_output=True, text=True, check=True).stdout.splitlines():
            f = l.split()
            if len(f) >= 7 and f[0].isdigit() and f[1].startswith('.text.'): out.append(f[1])
    return out

def crossing(elf, va, end):
    """functions of the linked image whose bytes span two 64 KiB pages: [(address, symbol, size)], lowest first. Flycast's
    dynarec (and any per-page code cache) must never see a block run from one demand-paged frame into the next: a
    block ending in a branch whose delay slot is the next page's first instruction caches that page's PC-relative
    literal loads as a host pointer into whatever frame held it at compile time."""
    out = []
    for f in nm_syms(elf, '-S'):
        if len(f) == 4 and f[2] in 'Tt':
            a, z = int(f[0], 16), int(f[1], 16)
            if va <= a < end and z and a // PAGE != (a + z - 1) // PAGE: out.append((a, f[3], z))
    return sorted(out)

def hot_closure(o, funcs, seeds):
    """seeds (read_hot: all the time by address, now and then with the most plays first, loads only), then every other overlay
    function they reach by direct calls (jal inside the overlay): a callee no log saw does not spread them over another page"""
    out, work = set(), [a for a in seeds if a in funcs]
    while work:
        a = work.pop()
        if a in out: continue
        out.add(a)
        for x in range(a, funcs[a], 4):
            w = o.w(x)
            if w >> 26 == 3:
                t = ((x + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
                if t in funcs and t not in out: work.append(t)
    kind = lambda n: (3, 0) if n is None else (0, 0) if n > 0 else (1, n) if n < 0 else (2, 0)
    return sorted(out, key=lambda a: (kind(seeds.get(a)), a))
# Paged windows (src/platform/dc_overlay.h DC_OVL_VA / DC_OVL_VSIZE / DC_OVL_MAXPG): each image is linked at its own
# window, so its SH-4 addresses never change and a page of it is its file's bytes. ENM_* 2 MiB, bosses 512 KiB.
OVL_VA, OVL_VSIZE, OVL_MAXPG, PAGE = 0x60000000, 0x01000000, 32, 0x10000
WIN = {'ENM_DAY': (0x60000000, 0x200000), 'ENM_NIGH': (0x60200000, 0x200000)}
WIN.update({n: (0x60400000 + k * 0x80000, 0x80000) for k, n in enumerate(NAMES[2:])})
TAB_CAP = {0x008CEA00: 0xC000, 0x00983B00: 0x3000}   # resident function-table bytes per region (DC_OVL_TAB1, DC_OVL_TABBUF)
DCO4 = 0x344F4344
def page_sum(b):
    """dc_ovl_hdr.sum of a page (src/platform/dc_overlay.c pg_unpack)"""
    s = 0
    for w in struct.unpack_from(f'<{len(b) // 4}I', b): s = ((s << 5 & 0xFFFFFFFF | s >> 27) ^ w) * 0x9E3779B1 & 0xFFFFFFFF
    return s
def pack_pages(plain, coldlz):
    """The image's 64 KiB pages packed as COLD.BIN's (src/mem/tools/coldlz.c, CLZ1: read into the end of the frame, decoded in place) ->
    (dc_ovl_hdr.pk, the sectors behind code_off: the pages one behind the other)"""
    subprocess.run([coldlz, plain, plain + '.clz'], check=True, stdout=subprocess.DEVNULL)
    z = open(plain + '.clz', 'rb').read(); size = os.path.getsize(plain)
    magic, zsize, n, hs = struct.unpack_from('<4I', z)
    if (magic, zsize, n) != (0x315A4C43, size, (size + PAGE - 1) // PAGE): raise SystemExit(f'overlays: {plain}.clz: not the pages of this image')
    info = [struct.unpack_from('<2I', z, 16 + 8 * k)[1] for k in range(n)]
    code = z[2048 * hs:]; code += bytes(-len(code) % 2048)
    if len(code) != 2048 * sum(((i & 0x7FFFFFFF) + 2047) // 2048 for i in info): raise SystemExit(f'overlays: {plain}.clz: page sizes')
    return info, code

def nm_syms(path, flag=None):
    r = subprocess.run(['sh-elf-nm'] + ([flag] if flag else []) + [path], capture_output=True, text=True, check=True).stdout
    return [l.split() for l in r.splitlines() if l.strip()]

def game_funcs_map(elf):
    """(PS2 address -> SH-4 address of every linked game function, game_funcs_count), from the main ELF's own game_funcs
    table (gamelink fnptr.c). A function linked under a config/symbols.txt name (e.g. 0xDBD90 = NNObject_Destruct) has
    no func_X symbol, but overlay code names it func_X."""
    sy = {f[2]: int(f[0], 16) for f in nm_syms(elf) if len(f) == 3}
    if '_game_funcs' not in sy: return {}, 0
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
    return dict(zip(w[0::2], w[1::2])), cnt

# Wrapped main functions (ld --wrap, Makefile GAME_WRAPS) and overlay calls. The image link has no --wrap: an overlay's
# reference to _func_X is an absolute symbol, which until 2026-12-24 was the ORIGINAL function, so a wrap that notes or
# invalidates something never saw overlay callers. Now every such name is the wrap, as for main image callers. By that change
# (all 11 images, base ff2c2a995) the callers of these moved to the wrap, each checked for calls from overlay code:
#   func_00109F00  timer owner into the tree: the wrap MUST see it (else its timers may never run); 11 overlays
#   func_0067D008  fprintf: only remembers the format for an abort report, then the original; 11 overlays
#   func_00681230  sprintf, func_001FF1D0 key pair test, memcpy, memset: exact replacements
#                  without state of their own (host tests); quicker, and 1FF1D0 is no longer a demand-paged page
# OVL_REAL: names whose overlay callers are to reach the original all the same: {name: reason}. Empty.
OVL_REAL = {}
def wrap_redirect(main):
    """main: symbol -> address; names of wrapped functions get the wrap's address. -> {address of an original: its names}"""
    orig = {}
    for w in [k for k in main if k.startswith('___wrap_') and '.' not in k]:
        n = '_' + w[len('___wrap_'):]
        if n in main and main[n] != main[w]:
            orig.setdefault(main[n], []).append(n)
            if n[1:] not in OVL_REAL: main[n] = main[w]
    return orig
def wrap_bypassed(have, main, orig):
    """references of an overlay that still end in the original of a wrapped function (another name of its address)"""
    return [f'{s[1:]} = original of {" ".join(x[1:] for x in orig[main[s]])}' for s in have if main[s] in orig and s[1:] not in OVL_REAL]

def read_ext(out, n):
    return {int(a, 16): int(e, 16) for a, e in (l.split() for l in open(os.path.join(out, f'ext_{n}.txt')) if l.strip())}

# ---- the MIPS text is never read (dc_overlay.c gives its whole pages back after attach) ----
LOADST = {0x1A, 0x1B, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D,
          0x2E, 0x31, 0x35, 0x36, 0x37, 0x39, 0x3D, 0x3E, 0x3F}   # every EE load / store (GPR, FPU, VU0, lq / sq)
def const_refs(get, funcs):
    """(load/store effective addresses with a constant base, formed constants) of the MIPS functions funcs {start: end}
    (get(a) = instruction word): forward constant propagation per function, lui / addiu / ori (the tools/mips2c.py
    folding rule) and addiu on a known address; two passes, the states arriving at a branch target are met (a value
    differing on any path is dropped), branch-likely delay slots count on the taken edge only, a call drops the
    caller-saved registers, no fact survives an unconditional transfer."""
    sys.path.insert(0, HERE)
    from gamelink import mips_dest
    ea, formed = [], []
    def meet(sts):
        out = dict(sts[0])
        for s in sts[1:]:
            for r in list(out):
                if s.get(r) != out[r]: del out[r]
        return out
    for fa, fe in funcs.items():
        ins = [get(a) for a in range(fa, fe, 4)]; n = len(ins)
        srcs = {}
        for final in (False, True):
            nsrcs = defaultdict(list); st = {}; reach = True; pend = None
            for i, w in enumerate(ins):
                into = srcs.get(i, []) if final else nsrcs.get(i, [])
                if into or not reach: st = meet(([st] if reach else []) + into) if (into or reach) else {}; reach = True
                op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF; s = imm - 0x10000 if imm & 0x8000 else imm
                xfer = None
                if op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) or (op == 1 and rt in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)) \
                   or (op in (0x11, 0x12) and rs == 8):
                    likely = op >= 0x14 or (op == 1 and rt & 2) or (op in (0x11, 0x12) and rt & 2)
                    xfer = ('br', i + 1 + s, likely, dict(st), op == 4 and rs == 0 and rt == 0)
                elif op == 2:
                    t = (((fa + 4 * i) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)) - fa
                    xfer = ('br', t // 4, False, None, True) if 0 <= t < 4 * n else ('stop',)
                elif op == 3 or (op == 0 and w & 0x3F == 9): xfer = ('call',)
                elif op == 0 and w & 0x3F == 8: xfer = ('stop',)
                if op in LOADST and final:
                    b = st.get(rs)
                    if b is not None: ea.append((fa + 4 * i, (b[1] + s) & 0xFFFFFFFF))
                d = mips_dest(w)
                if op == 0x0F: st[rt] = ('h', imm << 16)
                elif op in (0x09, 0x0D) and rs in st and (st[rs][0] == 'h' or op == 0x09):
                    c = (st[rs][1] + (imm if op == 0x0D else s)) & 0xFFFFFFFF
                    if final and st[rs][0] == 'h': formed.append((fa + 4 * i, c))
                    st[rt] = ('f', c)
                elif op == 0 and w & 0x3F in (0x21, 0x25, 0x2D) and (rs == 0 or rt == 0) and d:   # move
                    v = st.get(rt if rs == 0 else rs)
                    if v is None: st.pop(d, None)
                    else: st[d] = v
                elif d: st.pop(d, None)
                if pend is not None:                          # i is the delay slot of the transfer at i - 1
                    k = pend[0]
                    if k == 'call': st = {r: v for r, v in st.items() if r in CALLEE_SAVED}
                    elif k == 'stop': reach = False
                    else:
                        _, t, likely, pre, always = pend
                        if 0 <= t < n: nsrcs[t].append(dict(st))
                        if always: reach = False
                        elif likely: st = pre                 # not taken: the delay slot did not run
                    pend = None
                elif xfer is not None: pend = xfer
            srcs = nsrcs
    return ea, formed

def text_never_read(ovls):
    """Build-time proof for dc_overlay.c's release of the MIPS text [cstart, cend): no load / store of an overlay's own
    code and none of the main code has a constant address in it, the overlay's code forms no address in it but function
    entries, and its data holds none but entries and the case labels of its own switch tables (read by a function that
    jumps through a register). Main data words into it are reported (vtables / tables of the other overlay of the
    region, numbers): data of one overlay used while the other is loaded would read foreign bytes on the PS2 too.
    -> (violations, report); the runtime check is the OVL lines' 'released text pages touched' (pages backed again)."""
    bad, rep = [], {}
    for o, funcs in ovls:
        starts = set(funcs)
        ea, formed = const_refs(o.w, funcs)
        bad += [f'{o.name}: access {c:08X} at {a:08X}' for a, c in ea if o.cstart <= c < o.cend]
        bad += [f'{o.name}: address {c:08X} formed at {a:08X} (not a function entry)' for a, c in formed if o.cstart <= c < o.cend and c not in starts]
        jr = {fa for fa, fe in funcs.items() if any(o.w(x) >> 26 == 0 and o.w(x) & 0x3F == 8 and (o.w(x) >> 21) & 31 != 31 for x in range(fa, fe, 4))}
        srt = sorted(funcs); incode = {x for fa, fe in funcs.items() if fa >= o.cend for x in range(fa, fe, 4)}
        case = 0
        for a in range(o.cend, o.fend - 3, 4):
            w = o.w(a)
            if a in incode or not o.cstart <= w < o.cend or w in starts: continue
            i = bisect.bisect_right(srt, w) - 1
            if i >= 0 and w < funcs[srt[i]] and srt[i] in jr: case += 1
            else: bad.append(f'{o.name}: data word {w:08X} at {a:08X} points into the text (no entry, no case label)')
        rep[o.name] = dict(case_labels=case)
    ms = sorted({a for a, _ in inventory()['SLUS'] if BASE <= a < MAIN_TEXT_END})
    ea, formed = const_refs(mw, {a: (ms[k + 1] if k + 1 < len(ms) else MAIN_TEXT_END) for k, a in enumerate(ms)})
    mdata = [(a, mw(a)) for a in range(MAIN_TEXT_END, BASE + 0x7A2C00, 4)]
    for o, funcs in ovls:
        bad += [f'main code: access {c:08X} at {a:08X} ({o.name} text)' for a, c in ea if o.cstart <= c < o.cend]
        # main data words / formed main constants into the text that are no entry of any overlay of the region and lie
        # in no other overlay's data + bss: numbers (VIF packets, sizes, u16 pairs), listed for review
        oth = [(p, g) for p, g in ovls if p.region == o.region]
        def foreign(w): return any(w in g or (p is not o and p.cend <= w < p.fend + p.bss) for p, g in oth)
        rep[o.name]['main_numbers'] = sorted({f'{a:08X}:{w:08X}' for a, w in mdata + formed if o.cstart <= w < o.cend and not foreign(w)})
    return bad, rep

def run_image(args):
    """per overlay: objects + libgcc linked at its window (main symbols absolute from --elf) -> DCO4 image + tables"""
    out = args.out; img = os.path.join(out, 'img'); os.makedirs(img, exist_ok=True)
    man = json.load(open(os.path.join(out, 'manifest.json')))['overlays']
    only = set(args.only.split(',')) if args.only else None
    main = {}
    for f in sorted(nm_syms(args.elf), key=lambda f: len(f) == 3 and f[1].islower()):   # global definitions first
        if len(f) == 3 and f[1] in 'TtDdBbRrWwVvA': main.setdefault(f[2], int(f[0], 16))   # (absolute in the image link)
    gfm, gcount = game_funcs_map(args.elf)
    for a, sh in gfm.items(): main.setdefault(f'_func_{a:08X}', sh)   # functions linked under a name
    orig = wrap_redirect(main)
    if '_dc_ovl_missing' not in main: raise SystemExit(f'overlays: {args.elf} has no dc_ovl_missing')
    bindir = os.path.expanduser(args.bin)
    names = [n for n in sorted(man) if not only or n in only]
    ovl = {n: (Ovl(n, bindir), read_ext(out, n)) for n in names}
    # build-time proofs the runtime relies on: (1) the MIPS text is never read; (2) no overlay function can run with
    # interrupts masked or in an emulated interrupt handler (a page fault there cannot block for the disc), and no main
    # function newly needed resident because an overlay is loaded lies in .cold (tests/mem/pinned.py overlay contexts)
    h = hashlib.sha256(open(os.path.abspath(__file__), 'rb').read() + ELF)
    for n in names: h.update(n.encode() + ovl[n][0].img + repr(sorted(ovl[n][1].items())).encode())
    tp = os.path.join(out, 'textproof.json')
    c = json.load(open(tp)) if os.path.exists(tp) else {}
    if c.get('key') == h.hexdigest(): bad, trep = c['bad'], c['rep']
    else:
        bad, trep = text_never_read([ovl[n] for n in names])
        json.dump({'key': h.hexdigest(), 'bad': bad, 'rep': trep}, open(tp, 'w'), indent=1)
    if bad: raise SystemExit('overlays: the MIPS text is read (dc_overlay.c releases it):\n  ' + '\n  '.join(bad[:20]))
    sys.path.insert(0, os.path.join(PORT, 'tests', 'mem'))
    import pinned as PN
    _, ps2map, _ = PN.elf_info(args.elf)
    pins = PN.overlay_pins(ps2map, [(n, ovl[n][0].load, ovl[n][0].img, ovl[n][1]) for n in names], os.path.join(out, 'pinned_ovl.pkl'))
    pbad = [f'{n}: overlay function {x:08X} ({why})' for n, p in pins.items() for x, why in sorted(p['ovl'].items())]
    pbad += [f'{n}: main function {x:08X} at {ps2map[x]:08X} in .cold' for n, p in pins.items() for x in p['main']
             if x in ps2map and PN.COLD_LO <= ps2map[x] < PN.COLD_HI]
    if pbad: raise SystemExit('overlays: code reached with interrupts masked / in an interrupt handler is demand-paged:\n  ' + '\n  '.join(pbad[:20]))
    rep = {}; hotl = read_hot()
    gcc = ['sh-elf-gcc', '-m4-single', '-ml']
    lib = subprocess.run(gcc + ['-print-libgcc-file-name'], capture_output=True, text=True).stdout.strip()
    libdefs = {f[2] for f in nm_syms(lib) if len(f) == 3 and f[1] in 'TDR'}
    libnames = {d[1:] for d in libdefs}
    for n in names:
        m = man[n]; o, funcs = ovl[n]; va, wsize = WIN[n]
        objs = [l.strip() for l in open(os.path.join(out, f'objs_{n}.list')) if l.strip()]
        if len(objs) != len(m['chunks']): raise SystemExit(f'overlays: {n}: {len(m["chunks"]) - len(objs)} chunks without an object')
        defs, und = set(), set()
        for x in objs:
            for f in nm_syms(x):
                if len(f) == 2 and f[0] == 'U': und.add(f[1])
                elif len(f) == 3 and f[1] in 'TDBRCVW': defs.add(f[2])
        need = sorted(und - defs)
        have = [s for s in need if s in main]; miss = [s for s in need if s not in main]
        byp = wrap_bypassed(have, main, orig)
        if byp: raise SystemExit(f'overlays: {n}: calls that bypass a wrap (GAME_WRAPS): name the wrap in src/game/sdk_map.txt, or OVL_REAL with a reason:\n  ' + '\n  '.join(byp))
        # libgcc / libc helpers the main ELF does not hold come from libgcc in the image; others: named trap stubs
        trap = [s for s in miss if s not in libdefs]
        with open(os.path.join(img, f'main_{n}.ld'), 'w') as f:
            f.write(''.join(f'{s} = 0x{main[s]:08X};\n' for s in have))
        st = os.path.join(img, f'traps_{n}.c')
        with open(st, 'w') as f:   # main functions the overlay calls that the main link does not hold (gamelink roots)
            f.write('void dc_ovl_missing(const char *);\n' + ''.join(
                f'void t_{k}(void) __asm__("{s}");\nvoid t_{k}(void) {{ dc_ovl_missing("{s[1:]}"); }}\n' for k, s in enumerate(trap)))
        sto = st[:-2] + '.o'
        subprocess.run(['kos-cc', '-O2', '-c', st, '-o', sto], check=True)
        if trap:
            with open(os.path.join(img, f'main_{n}.ld'), 'a') as f: f.write(f'_dc_ovl_missing = 0x{main["_dc_ovl_missing"]:08X};\n')
        gone = sorted(a for a in hotl.get(n, ()) if a not in funcs)   # a list made from another image: placed nowhere
        if gone: print(f'overlays: {n}: {len(gone)} of {len(hotl[n])} hot names are no function of the image: ' + ' '.join(f'{a:08X}' for a in gone[:5]) + (' ..' if len(gone) > 5 else ''))
        hot = hot_closure(o, funcs, hotl.get(n, {}))
        hs = [f'.text.{o.sym(a)}' for a in hot]; hset = set(hs)
        rank = {f'.text.{o.sym(a)}': k for k, a in enumerate(read_order(n))}   # x.part.N, x.constprop.N stand with x
        rest = sorted((x for x in fn_sections(objs) if x not in hset), key=lambda x: rank.get('.'.join(x.split('.')[:3]), len(rank)))
        items = ([(x, f'    KEEP(*({x}))\n') for x in hs] + [('LIBGCC', '    *libgcc.a:(.text .text.*)\n')]
                 + [(x, f'    KEEP(*({x}))\n') for x in rest]
                 + [('REST', '    KEEP(*ovl_*.o(.text .text.*))\n    *(.text .text.*)\n')])
        keys = {k for k, _ in items}
        lds = os.path.join(img, f'ovl_{n}.ld'); elf = os.path.join(img, f'{n}.elf'); brk = []
        for _ in range(OVL_MAXPG + 1):   # link; a function crossing a page boundary gets ALIGN(page) before it; relink
            open(lds, 'w').write(LDS % (f'0x{va:08X}', ''.join(('    . = ALIGN(0x10000);\n' if k in brk else '') + t for k, t in items)))
            r = subprocess.run(gcc + ['-nostdlib', '-nostartfiles', '-Wl,--gc-sections', '-Wl,-T,' + lds, '-o', elf] + objs
                               + [sto, os.path.join(img, f'main_{n}.ld'), '-lgcc'], capture_output=True, text=True)
            if r.returncode: raise SystemExit(f'overlays: {n}: link failed: {r.stderr[-800:]}')
            x = crossing(elf, va, va + wsize)
            if not x: break
            a, sname, z = x[0]
            k = f'.text.{sname[1:]}' if f'.text.{sname[1:]}' in keys else 'LIBGCC' if sname[1:] in libnames else 'REST'
            if z > PAGE or k in brk: raise SystemExit(f'overlays: {n}: {sname} ({z} B at 0x{a:08X}) spans two 64 KiB pages')
            brk.append(k)
        else: raise SystemExit(f'overlays: {n}: page alignment did not converge')
        subprocess.run(['sh-elf-objcopy', '-O', 'binary', '-j', '.dco', elf, elf + '.bin'], check=True)
        b = open(elf + '.bin', 'rb').read()
        sizes = {l.split()[0]: (int(l.split()[1]), int(l.split()[2])) for l in subprocess.run(['sh-elf-size', '-A', elf],
                 capture_output=True, text=True).stdout.splitlines()[2:] if l.split() and l.split()[0].startswith('.')}
        other = [s for s, (z, _) in sizes.items() if z and s not in ('.dco',) and not s.startswith(('.debug', '.comment'))]
        if other: raise SystemExit(f'overlays: {n}: sections outside the read-only image (paged, never written): {other}')
        if sizes.get('.dco', (0, 0))[1] != va or len(b) != sizes['.dco'][0]: raise SystemExit(f'overlays: {n}: .dco not at 0x{va:08X}')
        npg = (len(b) + PAGE - 1) // PAGE
        if len(b) > wsize or npg > OVL_MAXPG or not OVL_VA <= va < va + wsize <= OVL_VA + OVL_VSIZE:
            raise SystemExit(f'overlays: {n}: {len(b)} B do not fit its window 0x{va:08X} + 0x{wsize:X}')
        sy = {f[2]: int(f[0], 16) for f in nm_syms(elf) if len(f) == 3}
        fsz = {f[3]: int(f[1], 16) for f in nm_syms(elf, '-S') if len(f) == 4}
        fn = []
        for a in sorted(funcs):
            s = sy.get(f'_{o.sym(a)}')
            if s is None or not va <= s < va + len(b): raise SystemExit(f'overlays: {n}: function {a:08X} not in the image')
            fn.append((a, s))
        p = json.load(open(os.path.join(out, f'patches_{n}.json')))
        own, unres = [], 0
        for at, w, kind in p['own']:   # own data word -> own function or main function (game_funcs), build-time values
            v = sy.get(f'_{o.sym(w)}') if kind == 'o' else gfm.get(w)
            own.append((at, v or 0)); unres += not v
        mainp = [(at, sy[f'_{o.sym(w)}'], w) for at, w in p['main']]
        if len(fn) * 8 > TAB_CAP[o.region]: raise SystemExit(f'overlays: {n}: function table {len(fn) * 8} B > {TAB_CAP[o.region]} B (dc_overlay.h)')
        sums = [page_sum(b[k * PAGE:(k + 1) * PAGE]) for k in range(npg)]
        info, code = pack_pages(elf + '.bin', args.coldlz)
        fn_off = DCO_HDR; own_off = fn_off + 8 * len(fn); main_off = own_off + 8 * len(own)
        code_off = (main_off + 12 * len(mainp) + 2047) & ~2047   # the tables lie before the code: an attach reads one run of sectors
        # hot block end (checked below): the last function that runs all the time; those behind it are not worth a pinned frame
        end = lambda least: max((sy[f'_{o.sym(a)}'] + fsz[f'_{o.sym(a)}'] for a in hot if hotl[n].get(a, least - 1) >= least), default=va)
        he = end(1)
        hdr = struct.pack('<20I16s', DCO4, m['id'], m['load'], va, len(b), npg, o.cstart, o.cend, o.fend, len(fn), fn_off,
                          len(own), own_off, len(mainp), main_off, unres, main['_dc_ovl_missing'], gcount, he - va, code_off, n.encode())
        for t in (sums, info): hdr += struct.pack(f'<{OVL_MAXPG}I', *(t + [0] * (OVL_MAXPG - npg)))
        data = (hdr.ljust(DCO_HDR, b'\0') + b''.join(struct.pack('<2I', *x) for x in fn)
                + b''.join(struct.pack('<2I', *x) for x in own) + b''.join(struct.pack('<3I', *x) for x in mainp)).ljust(code_off, b'\0') + code
        dst = os.path.join(img, n + '.SH4')
        if not os.path.exists(dst) or open(dst, 'rb').read() != data: open(dst, 'wb').write(data)
        rep[n] = dict(code=len(b), va=va, pages=npg, functions=len(fn), fn_bytes=8 * len(fn), own=len(own), main=len(mainp),
                      unresolved=unres, main_syms=len(have), libgcc=sorted(s for s in miss if s in libdefs), traps=sorted(trap),
                      mips_text=m['text'], text=trep[n])
        if hot:   # the hot block must be the start of the window (the link placed it first)
            if min(sy[f'_{o.sym(a)}'] for a in hot) != va: raise SystemExit(f'overlays: {n}: hot block not at the window start')
            rep[n]['hot'] = dict(functions=len(hot), bytes=he - va, pages=(he - va + PAGE - 1) // PAGE)
            print(f'overlay {n}: hot block {len(hot)} functions ({sum(c > 0 for c in hotl[n].values())} that run all the time = {he - va} B; '
                  f'all a log saw {max(end(1), end(0), end(-1 << 30)) - va} B; + direct callees) = '
                  f'{(he - va + PAGE - 1) // PAGE} page(s) at the window start')
        rep[n]['page_aligned'] = brk
        print(f'overlay {n}: {len(brk)} function(s) moved to a page start (no function spans two 64 KiB pages)')
        print(f'overlay {n}: SH-4 image {len(b)} B at 0x{va:08X} ({npg} pages, {len(b) / max(1, m["text"]):.2f}x the MIPS text '
              f'{m["text"]} B), {len(fn)} functions ({8 * len(fn)} B resident), {len(own)} + {len(mainp)} code pointers '
              f'({unres} unresolved), {len(have)} main symbols, {len(trap)} trap stubs; MIPS text: {trep[n]["case_labels"]} case '
              f'labels, {len(trep[n]["main_numbers"])} main numbers in its range')
        if args.disc:
            d = os.path.join(args.disc, 'BIN'); os.makedirs(d, exist_ok=True)
            for src, nm_ in ((dst, n + '.SH4'), (os.path.join(bindir, n + '.BIN'), n + '.BIN')):
                to = os.path.join(d, nm_)
                if not os.path.exists(to) or open(to, 'rb').read() != open(src, 'rb').read(): shutil.copyfile(src, to + '.tmp'); os.replace(to + '.tmp', to)   # `to` may be a hard link into another tree's disc
    json.dump(rep, open(os.path.join(img, 'images.json'), 'w'), indent=1, sort_keys=True)
    traps = {n: r['traps'] for n, r in rep.items() if r['traps']}
    if traps and not args.allow_traps:
        raise SystemExit('overlays: main symbols missing from the main ELF (add them to src/game/overlay_roots.txt): '
                         + '; '.join(f'{n}: {", ".join(t[:6])}' for n, t in traps.items()))

def run_hot(args):
    """PROF serials (tools/prof: 'PROF R pc pr n ...' triples), cache simulator dumps (cachesim_K.txt) or lists of tests/mem/coldall.py --hot ('P pc 1', 'S pc' now and
    then in a play, 'L pc' outside the plays only), or any serial (its 'OVL: pi' lines) -> HOT: every overlay function a sample's pc or pr falls in, by the image ELFs of --out (img/<NAME>.elf, linked at the run-time windows), merged into the file (sample counts add up)."""
    img = os.path.join(args.out, 'img'); syms = []
    for n in NAMES:
        e = os.path.join(img, f'{n}.elf')
        if not os.path.exists(e): continue
        for f in nm_syms(e, '-S'):
            if len(f) == 4 and f[2] in 'Tt' and re.fullmatch(r'_func_[0-9A-F]{8}', f[3]): syms.append((int(f[0], 16), int(f[1], 16), n, int(f[3][6:], 16)))
    syms.sort(); starts = [x[0] for x in syms]; hits = {}; seen = {}
    for path in args.serial:
        upd = 0; play = False
        for l in open(path, errors='replace'):
            if l.startswith('H updates '): upd = int(l.split()[2])
            if l.startswith('P ') and l.split()[2] != '0':   # cache simulator dump (docs/SH4_PERF.md): each function run in the window, once
                v = int(l.split()[1], 16); i = bisect.bisect_right(starts, v) - 1
                if OVL_VA <= v < OVL_VA + OVL_VSIZE and i >= 0 and v == starts[i]:
                    if 2 * int(l.split()[2]) < upd: k = (syms[i][2], syms[i][3]); seen[k] = seen.get(k, 0) - 1   # not in every update
                    else: hits.setdefault(syms[i][2], {})[syms[i][3]] = 1
                continue
            if l.startswith('cold: play '): play = l.startswith('cold: play start')
            if l.startswith('OVL: pi '):                     # serial: the code that read a page from the disc
                v = int(l.split()[3], 16); i = bisect.bisect_right(starts, v) - 1
                if i >= 0 and v < syms[i][0] + syms[i][1]: k = (syms[i][2], syms[i][3]); seen[k] = seen.get(k, 0) - play
                continue
            if l[:2] in ('S ', 'L '):
                v = int(l.split()[1], 16); i = bisect.bisect_right(starts, v) - 1
                if i >= 0 and v == starts[i]: k = (syms[i][2], syms[i][3]); seen[k] = seen.get(k, 0) - (l[0] == 'S')
                continue
            if not l.startswith('PROF R '): continue
            w = l.split()[2:]
            for k in range(0, len(w) - 2, 3):
                for t in w[k:k + 2]:
                    try: v = int(t, 16)
                    except ValueError: continue
                    i = bisect.bisect_right(starts, v) - 1
                    if OVL_VA <= v < OVL_VA + OVL_VSIZE and i >= 0 and v < syms[i][0] + syms[i][1]:
                        hits.setdefault(syms[i][2], {}).setdefault(syms[i][3], 0); hits[syms[i][2]][syms[i][3]] += 1
    old = open(HOT).read().splitlines() if os.path.exists(HOT) else []
    head = [l for l in old if l.startswith('#')]
    tot = {}
    for l in old:
        f = l.split()
        if len(f) >= 3 and not l.startswith('#'): tot[(f[0], int(f[1], 16))] = int(f[2])
    for n, h in hits.items():
        for a, c in h.items(): tot[(n, a)] = max(tot.get((n, a), 0), 0) + c
    for k, c in seen.items():
        if tot.get(k, 0) <= 0: tot[k] = tot.get(k, 0) + c
    if not head: head = ['# hot overlay functions (tools/overlays.py hot, from PROF samples of gameplay runs): NAME PS2-address samples',
                         '# (-N: in N plays, not all the time; 0: only outside the plays); the image link puts them in this order',
                         '# + their direct callees first in the window (fewer pages per game update and per load)']
    open(HOT, 'w').write('\n'.join(head + [f'{n} {a:08X} {c}' for (n, a), c in sorted(tot.items())]) + '\n')
    for n in sorted(hits): print(f'hot: {n}: {len(hits[n])} functions, {sum(hits[n].values())} samples')

def run_roots(args):
    """roots.txt of the last build (jal targets + own-data words + names the translated objects leave undefined)"""
    print(open(os.path.join(args.out, 'roots.txt')).read(), end='')

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('cmd', choices=['gen', 'build', 'image', 'roots', 'hot'])
    ap.add_argument('--bin', default=os.environ.get('UNLEASHED_GAME', '~/Desktop/game') + '/PS2ROOT/BIN')
    ap.add_argument('--out', default=os.path.join(PORT, 'build', 'overlays')); ap.add_argument('--funcs'); ap.add_argument('--masks')
    ap.add_argument('--only'); ap.add_argument('--mips2c'); ap.add_argument('--jobs', type=int, default=1)
    ap.add_argument('--elf'); ap.add_argument('--disc'); ap.add_argument('--coldlz', default='build/coldlz'); ap.add_argument('--allow-traps', action='store_true')
    ap.add_argument('serial', nargs='*', help='hot: PROF serial logs')
    a = ap.parse_args()
    {'gen': run_gen, 'build': run_build, 'image': run_image, 'roots': run_roots, 'hot': run_hot}[a.cmd](a)
    if a.cmd == 'gen': print(open(os.path.join(a.out, 'manifest.json')).read())

if __name__ == '__main__': main()
