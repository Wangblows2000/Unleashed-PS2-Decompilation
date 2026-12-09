#!/usr/bin/env python3
"""Data-window code pointers whose target is NOT linked (ABI audit section 28).

fnptr.c rewrites a data-window word that equals the PS2 address of a LINKED function to its SH-4 address at boot.
A word whose target is not in the link closure stays a raw MIPS address; a native or translated caller that loads it
and calls through it jumps to 0x00xxxxxx (b25 Dragon Road: `FAULT pc 003fd670 tea 003fd670`, func_001F8480 calls
the gimmick factory at +0x4C of record GIM_SONIC_SPRING in the table 0x7BFE10, which func_001F84C0 walks with
`addiu v0, v0, 0x54`; 0x3FD670 was never linked).

Every word in the data window [0x6FF200, 0x9A6980) equal to an inventory function start (build/game/funcaddrs.txt)
and absent from game_funcs (build/game/fnptr.c) is classified:
  FAIL unmapped   the target IS linked (a text symbol of build/unleashed.elf names its address: SYMBOL-named instance
                  of a multi-instance family unit) but game_funcs has no entry, so fnptr.c leaves the word raw (b25 0x3C:
                  vtable 0x8510F0 slot 1 -> 0x255A30, message dispatch 0x10C1A0 faulted at pc 00255A30)
  FAIL walked     inside a record array a LINKED function walks with a pointer (formed base + `addiu r, r, S`,
                  8 <= S <= 0x100, >= 3 consecutive records hold a function start at that offset): reachable data
  FAIL chain      reached from an address a LINKED function forms through data pointers (depth 1-3, 0x40 bytes per
                  object): a record held by pointer in another record
  FAIL table      entry of a function table with NULL holes (>= 2 function starts, <= 16 NULL words between two)
                  that gamelink links whole (the table starts at most 0x100 after an address a LINKED function forms,
                  or holds it and starts at most 0x1000 before it): CRI cvFs device interfaces leave unsupported operations NULL, DVCI 0x791278 +0x60
                  0x6B9F58 / MFCI 0x796EA0 +0x60 0x6BE640 sit after the holes and the linked dispatcher func_006B6D98
                  calls handle->dev->+0x60 (section 29)
  WARN addressed  within 0x100 bytes after a data address a LINKED function forms (lui+addiu/ori, gp-relative,
                  base+offset loads/stores): a hook or record field the closure policy does not follow (game range)
  note vtable     slot of an MW vtable {rtti | 0, 0 | -offset, ...} (a class no linked code constructs)
  note jumptable  case label of the addressing function's own switch table (translated with the function): the
                  target lies in the 0x4000 bytes after it and it dispatches through a register (`jr r`, r != ra)
  note other      no linked code addresses it (vtables of unlinked classes, tables of unlinked code)
Frame fragments (first `addiu sp` positive: shared tails, never callback targets) are skipped, as fnptr.c does.
Output build-abi/data_fnptr/report.txt; exit status 1 when a FAIL row exists.
usage: ~/src/venv/bin/python tools/audit/data_fnptr.py [--gamelink PATH] [--elf MAIN_ELF (default build/unleashed.elf)]"""
import os, sys, re, struct, bisect, collections, importlib.util
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REPO = os.path.dirname(os.path.dirname(PORT))
os.chdir(PORT)
GL = sys.argv[sys.argv.index('--gamelink') + 1] if '--gamelink' in sys.argv else os.path.join('tools', 'gamelink.py')
sys.path.insert(0, os.path.join(PORT, 'tools'))
_argv = sys.argv; sys.argv = [GL]
spec = importlib.util.spec_from_file_location('gamelink_audit', GL); G = importlib.util.module_from_spec(spec); spec.loader.exec_module(G)
sys.argv = _argv
LO, TEXT_END = 0x00600000, 0x006FF200
ELF = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
IMG = open(os.path.join('build', 'psdata.bin'), 'rb').read()
def W(x): return struct.unpack_from('<I', IMG, x - LO)[0] if LO <= x <= LO + len(IMG) - 4 else None
def welf(a): return struct.unpack_from('<I', ELF, 0x200 + a - 0xD0000)[0]
starts = sorted({int(l.split()[0].replace('func_', ''), 16) for l in open(os.path.join('build', 'game', 'funcaddrs.txt')) if l.strip()})
S = set(starts)
fn = open(os.path.join('build', 'game', 'fnptr.c')).read()
linked = {int(x, 16) for x in re.findall(r'\{0x([0-9A-F]{8})u, \w+\},', fn.split('game_funcs[]')[1])}

def elf_linked():
    """Original addresses of the text symbols build/unleashed.elf defines (func_X, sym_X, SYMBOL / C++ names via the
    gamelink index): the functions that are linked, whether or not game_funcs maps them."""
    import subprocess
    elf = sys.argv[sys.argv.index('--elf') + 1] if '--elf' in sys.argv else os.path.join('build', 'unleashed.elf')
    if not os.path.exists(elf): raise SystemExit(f'data_fnptr: {elf} missing (a link in progress?)')
    r = subprocess.run(['sh-elf-nm', elf], capture_output=True, text=True)
    if r.returncode: raise SystemExit(f'data_fnptr: sh-elf-nm {elf} failed (source env.sh): ' + r.stderr[-200:])
    _, names, _ = G.index()
    out = {}
    for l in r.stdout.splitlines():
        f = l.split()
        if len(f) == 3 and f[1] in 'Tt' and f[2].startswith('_'):
            b = G.addr_of(f[2][1:], names)
            if b is not None and 0xD0000 <= b < TEXT_END: out.setdefault(b, f[2][1:])
    return out

def is_fragment(a):   # same rule as tools/gamelink.py (fnptr.c): first addiu sp is positive
    if not 0x000D0000 <= a < 0x006FF200: return False
    for k in range(512):
        w = welf(a + 4 * k)
        if w >> 16 == 0x27BD: return not w & 0x8000
        if w == 0x03E00008:
            d = welf(a + 4 * k + 4)
            return d >> 16 == 0x27BD and not d & 0x8000
    return False

def walked_tables(a, cache={}):
    """(c, S): c formed into register r (lui + addiu/ori) and r advanced by addiu r, r, S in the function at a."""
    if a in cache: return cache[a]
    k = bisect.bisect_right(starts, a); end = min(starts[k] if k < len(starts) else a + 0x4000, a + 0x4000)
    hi = {}; formed = collections.defaultdict(set); step = collections.defaultdict(set)
    for pc in range(a, end, 4):
        if not 0xD0000 <= pc < 0x6FF200: break
        w = welf(pc); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if op == 0x0F: hi[rt] = imm << 16; continue
        if op == 0x09 and rs == rt and rs not in hi and 8 <= simm <= 0x100 and not simm & 3: step[rt].add(simm)
        if op in (0x09, 0x0D) and rs in hi: formed[rt].add((hi[rs] + (imm if op == 0x0D else simm)) & 0xFFFFFFFF)
        hi.pop(G.mips_dest(w), None)
    cache[a] = out = sorted((c, s) for r in formed for c in formed[r] for s in step.get(r, ()))
    return out

def strided_run(c, s):
    out = []
    if not LO <= c < LO + len(IMG) or c & 3: return out
    for k in range(0, s, 4):
        if W(c + k) not in S or W(c + k + s) not in S or W(c + k + 2 * s) not in S: continue
        i = 0
        while W(c + k + s * i) in S: out.append((c + k + s * i, W(c + k + s * i))); i += 1
    return out

def has_jr(a, cache={}):
    """the function at a dispatches through a register (`jr r`, r != ra): a switch jump table user"""
    if a not in cache:
        k = bisect.bisect_right(starts, a); end = min(starts[k] if k < len(starts) else a + 0x4000, a + 0x4000)
        cache[a] = any((lambda w: w & 0xFC1FFFFF == 0x00000008 and (w >> 21) & 31 != 31)(welf(pc))
                       for pc in range(a, end, 4) if 0xD0000 <= pc < TEXT_END)
    return cache[a]

HOLE = 16   # tools/gamelink.py FN_TABLE_HOLE
def table_runs():
    """[lo, hi) function tables with NULL holes, as tools/gamelink.py fn_table_runs (local copy: the audit applies
    the rule whatever gamelink version built the tree)"""
    lo, hi = [], []; n_img = LO + len(IMG) - 3; o = LO
    def isf(w): return w >= G.TEXT_LO and w in S
    while o < n_img:
        st = o; n = 0; end = o
        while o < n_img:
            if isf(W(o)): o += 4; n += 1; end = o; continue
            z = o
            while n and z < n_img and z - o < 4 * HOLE and W(z) == 0: z += 4
            if z > o and z < n_img and isf(W(z)): o = z; continue
            break
        if n >= 2: lo.append(st); hi.append(end)
        o = max(end, st + 4)
    return lo, hi

def in_vtable(at):
    """Slot of an MW vtable {rtti | 0, 0 | -offset, slots...}: the run of code words holding `at` follows that header.
    Unlinked slots belong to classes no linked code constructs (linked vtables get every slot linked)."""
    r = at
    while W(r - 4) is not None and W(r - 4) in S: r -= 4
    h1, h0 = W(r - 4), W(r - 8)
    return h1 is not None and (h1 == 0 or h1 >= 0xFFFF0000) and h0 is not None and (h0 == 0 or LO <= h0 < 0x00A00000)

if __name__ == '__main__':
    named = elf_linked()
    walked = {}; near = []; dcache = {}
    for a in sorted(x for x in linked if 0xD0000 <= x < 0x6FF200):
        for c, s in walked_tables(a):
            for at, t in strided_run(c, s): walked.setdefault(at, (a, c, s))
        for c in G.data_addrs(ELF, starts, a, dcache):
            if LO <= c < LO + len(IMG): near.append((c, a))
    near.sort(); nk = [c for c, _ in near]
    chain = {}   # data words reached through data pointers from formed addresses (depth 1-3, 0x40-byte objects)
    for c, a in near:
        front = [(c, 0)]; seen = set()
        while front:
            p, dep = front.pop()
            if p in seen or dep > 3: continue
            seen.add(p)
            for o in range(p, p + 0x40, 4):
                x = W(o)
                if x is None: break
                if dep and x in S: chain.setdefault(o, (a, c, dep))
                elif x and LO <= x < LO + len(IMG) and not x & 3 and x not in seen: front.append((x, dep + 1))
    table = {}   # entries of holed function tables gamelink's whole-table rule reaches from a linked formed address
    for lo_, hi_ in zip(*table_runs()):
        k = bisect.bisect_left(nk, lo_ - 0x100)
        if k < len(nk) and nk[k] < hi_ and nk[k] <= lo_ + 0x1000:
            for o in range(lo_, hi_, 4): table.setdefault(o, (lo_, near[k][0], near[k][1]))
    rows = collections.defaultdict(list)
    for at in range(TEXT_END, LO + len(IMG) - 3, 4):
        t = W(at)
        if t not in S or t in linked or not G.in_code(t) or t == TEXT_END or is_fragment(t): continue
        if t in named:
            rows['FAIL unmapped'].append(f'{at:08X} -> {t:08X}  linked as {named[t]} but not in game_funcs'); continue
        if at in walked:
            a, c, s = walked[at]; rows['FAIL walked'].append(f'{at:08X} -> {t:08X}  table 0x{c:06X} stride 0x{s:X} walked by func_{a:08X}')
            continue
        if at in chain:
            a, c, dep = chain[at]; rows['FAIL chain'].append(f'{at:08X} -> {t:08X}  depth {dep} from 0x{c:06X} formed by func_{a:08X}')
            continue
        k = bisect.bisect_right(nk, at) - 1
        if k >= 0 and at - nk[k] < 0x100 and near[k][1] <= t < near[k][1] + 0x4000 and has_jr(near[k][1]):
            rows['note jumptable'].append(f'{at:08X} -> {t:08X}  in func_{near[k][1]:08X}'); continue   # own switch table
        if at in table:
            lo_, c, a = table[at]; rows['FAIL table'].append(f'{at:08X} -> {t:08X}  in table 0x{lo_:06X} +0x{at - lo_:X} (NULL holes) near 0x{c:06X} formed by func_{a:08X}')
            continue
        if in_vtable(at): rows['note vtable'].append(f'{at:08X} -> {t:08X}'); continue
        if k >= 0 and at - nk[k] < 0x100:
            rows['WARN addressed'].append(f'{at:08X} -> {t:08X}  +0x{at - nk[k]:X} from 0x{nk[k]:06X} formed by func_{near[k][1]:08X}')
        else: rows['note other'].append(f'{at:08X} -> {t:08X}')
    os.makedirs(os.path.join('build-abi', 'data_fnptr'), exist_ok=True)
    with open(os.path.join('build-abi', 'data_fnptr', 'report.txt'), 'w') as f:
        for k in ('FAIL unmapped', 'FAIL walked', 'FAIL chain', 'FAIL table', 'WARN addressed', 'note vtable', 'note jumptable', 'note other'):
            f.write(f'# {k}: {len(rows[k])}\n' + ''.join(f'{k.split()[0]} {r}\n' for r in rows[k]))
    print(f'data_fnptr: game_funcs {len(linked)}, ELF-named {len(named)}; data-window code pointers left raw: unmapped '
          f'{len(rows["FAIL unmapped"])} (FAIL), walked {len(rows["FAIL walked"])} (FAIL), chain {len(rows["FAIL chain"])} (FAIL), table {len(rows["FAIL table"])} (FAIL), '
          f'addressed {len(rows["WARN addressed"])} (WARN), vtable slots {len(rows["note vtable"])}, other {len(rows["note other"])} '
          f'-> build-abi/data_fnptr/report.txt')
    sys.exit(1 if any(rows[k] for k in rows if k.startswith('FAIL')) else 0)
