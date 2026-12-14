#!/usr/bin/env python3
"""Symbolize src/prof/dc_prof.c serial dumps.

usage: symbolize.py SERIAL.txt ELF [--map LINK.map] [--windows A-B] [--fields A-B [--vbl-offset N]] [--top N] [--callers N] [--per-window]
                    [--csv OUT.csv] [--symbols config/symbols.txt]

Self time per function (exact sampled PC -> enclosing ELF symbol, `sh-elf-nm -n -S`), origin class per function from
the link map (object path of the input .text section), PS2 address (func_XXXXXXXX names, else config/symbols.txt),
caller attribution from the (pc, pr) table (PR is the return address: exact for leaf functions, stale for non-leaves),
per-thread totals. SQCHECK (dc_sqcheck) and idle samples are reported but excluded from the ranked percentages.
With PROF F lines (rendered frames per window) every function also gets ms per frame: samples * 1000 / hz / frames.
Class 'sdk': the function is a native implementation that src/game/sdk_map.txt aliases a PS2 SDK/libc address to.
"""
import argparse, bisect, collections, os, re, subprocess, sys

CLASSES = [  # (regex on object path, class)
    (r'dc_sqcheck', 'sqcheck'),
    (r'build[^/]*/game/obj/(bin2asm|asm)/', 'mips2c'),
    (r'build[^/]*/game/obj/', 'decomp'),
    (r'build[^/]*/game/(stubs|fnptr)\.o', 'stubs'),
    (r'build[^/]*/obj/vu[01]/', 'vu'),
    (r'build[^/]*/obj/prof/|dc_prof\.o', 'profiler'),
    (r'build[^/]*/obj/', 'platform'),
    (r'libkallisti|/kernel/|/addons/', 'kos'),
    (r'libgcc', 'libgcc'),
    (r'libstdc\+\+|libsupc\+\+', 'libstdc++'),
    (r'libc\.a|libm\.a|newlib|libg\.a', 'libc'),
]
IDLE_FUNCS = {'thd_idle_task', 'arch_sleep', 'thd_block_now'}


def classify(path):
    for rx, c in CLASSES:
        if re.search(rx, path):
            return c
    return 'other'


def parse_serial(path):
    wins, cur, bad = [], None, 0
    for raw in open(path, 'rb'):
        ln = raw.decode('latin-1').rstrip('\r\n')
        i = ln.find('PROF ')
        if i < 0:
            continue
        t = ln[i:].split()
        try:
            k = t[1]
            if k == 'W':
                cur = dict(seq=int(t[2]), t_ms=int(t[3]), samples=int(t[4]), dropped=int(t[5]), hz=int(t[6]),
                           paused=int(t[7]), tag=t[8] if len(t) > 8 else '-', thr={}, pc=collections.Counter(),
                           pr=collections.Counter(), sc=collections.Counter(), done=False, frames=None, vbl=None)
            elif cur is None:
                continue
            elif k == 'T':
                cur['thr'][int(t[2])] = (int(t[3]), ' '.join(t[4:]))
            elif k == 'F':
                cur['frames'], cur['vbl'] = int(t[2]), int(t[3])
            elif k == 'P':
                v = [int(x, 16) for x in t[2:]]
                if len(v) % 2:
                    raise ValueError
                for j in range(0, len(v), 2):
                    cur['pc'][v[j]] += v[j + 1]
            elif k == 'R':
                v = [int(x, 16) for x in t[2:]]
                if len(v) % 3:
                    raise ValueError
                for j in range(0, len(v), 3):
                    cur['pr'][(v[j], v[j + 1])] += v[j + 2]
            elif k in ('SC', 'SC+'):   # strcmp callers (dc_prof.c sc_report): SC <calls> <lost> | (pr n)...
                v = [int(x, 16) for x in t[(t.index('|') + 1) if k == 'SC' else 2:]]
                if len(v) % 2:
                    raise ValueError
                for j in range(0, len(v), 2):
                    cur['sc'][v[j]] += v[j + 1]
            elif k == 'E':
                cur['done'] = True
                wins.append(cur)
                cur = None
        except (ValueError, IndexError):
            bad += 1
    return wins, bad


def load_syms(elf):
    out = subprocess.run(['sh-elf-nm', '-n', '-S', '--defined-only', elf], capture_output=True, text=True).stdout
    syms = []
    for ln in out.splitlines():
        p = ln.split()
        if len(p) == 4 and p[2] in 'TtWw':
            syms.append((int(p[0], 16), int(p[1], 16), p[3][1:] if p[3].startswith('_') else p[3]))
        elif len(p) == 3 and p[1] in 'TtWw':
            syms.append((int(p[0], 16), 0, p[2][1:] if p[2].startswith('_') else p[2]))
    syms.sort()
    # several names at one address (aliases): prefer a sized, non-local, non-$ name
    best = {}
    for a, s, n in syms:
        o = best.get(a)
        if o is None or (s and not o[0]) or (n.startswith('func_') and not o[1].startswith('func_')):
            best[a] = (s, n)
    addrs = sorted(best)
    return addrs, [best[a] for a in addrs]


def load_map(path):
    """input .text sections: [(start, size, object)]"""
    secs, pend = [], None
    rx_full = re.compile(r'^\s*(\.text\S*)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S.*)$')
    rx_name = re.compile(r'^\s*(\.text\S*)\s*$')
    rx_cont = re.compile(r'^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S.*)$')
    for ln in open(path, errors='replace'):
        m = rx_full.match(ln)
        if m:
            a, s = int(m.group(2), 16), int(m.group(3), 16)
            if s:
                secs.append((a, s, m.group(4).strip()))
            pend = None
            continue
        m = rx_name.match(ln)
        if m:
            pend = m.group(1)
            continue
        if pend:
            m = rx_cont.match(ln)
            if m:
                a, s = int(m.group(1), 16), int(m.group(2), 16)
                if s:
                    secs.append((a, s, m.group(3).strip()))
            pend = None
    secs.sort()
    return secs


def load_dwarf(elf):
    """without a link map: .debug_aranges ranges -> compile-unit name (platform/KOS/newlib/libgcc/VU carry debug info;
    gamelink objects do not, so a game PC falls outside every range)"""
    names, cur = {}, None
    out = subprocess.run(['sh-elf-readelf', '--debug-dump=info', '--dwarf-depth=1', elf], capture_output=True,
                         text=True).stdout
    for ln in out.splitlines():
        m = re.match(r'\s*Compilation Unit @ offset (0x[0-9a-f]+):', ln)
        if m:
            cur = int(m.group(1), 16)
            continue
        m = re.match(r'\s*<[0-9a-f]+>\s+DW_AT_name\s*:.*?:?\s*([^\s:][^:]*)$', ln)
        if m and cur is not None and cur not in names:
            names[cur] = m.group(1).strip()
    secs, cu = [], None
    out = subprocess.run(['sh-elf-readelf', '--debug-dump=aranges', elf], capture_output=True, text=True).stdout
    for ln in out.splitlines():
        m = re.match(r'\s*Offset into .debug_info:\s+(0x[0-9a-f]+|\d+)', ln)
        if m:
            cu = int(m.group(1), 0)
            continue
        m = re.match(r'\s+([0-9a-f]{8})\s+([0-9a-f]{8})\s*$', ln)
        if m and cu is not None:
            a, n = int(m.group(1), 16), int(m.group(2), 16)
            if n:
                secs.append((a, n, 'dwarf:' + names.get(cu, '?')))
    secs.sort()
    return secs


DWARF_CLASSES = [
    (r'dc_sqcheck', 'sqcheck'), (r'src/prof/', 'profiler'), (r'src/platform/|dwarf:src/', 'platform'),
    (r'build/vu[01]/', 'vu'), (r'build/game/', 'stubs'), (r'newlib', 'libc'), (r'libgcc', 'libgcc'),
    (r'libstdc\+\+|libsupc\+\+', 'libstdc++'), (r'dwarf:', 'kos'),
]


def load_mips2c(dirs):
    """PS2 addresses of the functions gamelink translated with mips2c (file names end in _XXXXXXXX.cpp): decomp asm
    fallbacks (build/game/mips2c) and bin2asm disassemblies of functions without decomp source (build/game/bin2asm/asm)"""
    r = set()
    for d in dirs.split(','):
        if d and os.path.isdir(d):
            for n in os.listdir(d):
                m = re.search(r'([0-9A-Fa-f]{8})\.cpp$', n)
                if m:
                    r.add(int(m.group(1), 16))
    return r


def load_libgcc():
    """names defined by the toolchain's libgcc.a (no DWARF in the KOS toolchain build, so aranges cannot place them)"""
    try:
        lib = subprocess.run(['sh-elf-gcc', '-ml', '-m4-single', '-print-libgcc-file-name'], capture_output=True,
                             text=True).stdout.strip()
        out = subprocess.run(['sh-elf-nm', '--defined-only', lib], capture_output=True, text=True).stdout
    except OSError:
        return set()
    return {p[2].lstrip('_') for p in (l.split() for l in out.splitlines()) if len(p) == 3 and p[1] in 'Tt'}


def load_libc():
    """names defined by the toolchain's newlib libc.a / libm.a (assembly string routines carry no DWARF)"""
    r = set()
    for lib in ('libc.a', 'libm.a'):
        try:
            path = subprocess.run(['sh-elf-gcc', '-ml', '-m4-single', '-print-file-name=' + lib], capture_output=True,
                                  text=True).stdout.strip()
            out = subprocess.run(['sh-elf-nm', '--defined-only', path], capture_output=True, text=True).stdout
        except OSError:
            continue
        r |= {p[2].lstrip('_') for p in (l.split() for l in out.splitlines()) if len(p) == 3 and p[1] in 'Tt'}
    return r


def load_sdk(path):
    """native names src/game/sdk_map.txt aliases PS2 addresses to (`0xADDR name  # comment`)"""
    r = set()
    if os.path.exists(path):
        for ln in open(path, errors='replace'):
            m = re.match(r'\s*0x([0-9A-Fa-f]+)\s+(\w+)', ln)
            if m:
                r.add(m.group(2)); r.add('func_%08X' % int(m.group(1), 16))   # native name and the PS2 alias symbol
    return r


def load_ps2(path):
    d = {}
    if path and os.path.exists(path):
        for ln in open(path, errors='replace'):
            m = re.match(r'\s*([^\s=]+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', ln)
            if m:
                d.setdefault(m.group(1), int(m.group(2), 16))
    return d


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('serial'); ap.add_argument('elf')
    ap.add_argument('--map'); ap.add_argument('--windows', default='')
    ap.add_argument('--fields', default='', help='A-B: only windows lying inside emulator fields A..B (harness '
                    'input.log / frames.csv numbering; needs PROF F lines; window position = running vblank sum)')
    ap.add_argument('--vbl-offset', type=int, default=0, help='field at which KOS vblank counting starts (pvr_init)')
    ap.add_argument('--top', type=int, default=40); ap.add_argument('--callers', type=int, default=12)
    ap.add_argument('--per-window', action='store_true'); ap.add_argument('--csv')
    ap.add_argument('--busy', action='store_true', help='only busy CPU: non-idle share of samples (all game, audio, '
                    'streaming, paging work; profiler excluded) per window, then mean / median / peak')
    ap.add_argument('--symbols', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../../../config/symbols.txt'))
    ap.add_argument('--demangle', action='store_true')
    here = os.path.dirname(os.path.abspath(__file__))
    ap.add_argument('--mips2c-dir', default=os.path.join(here, '../../build/game/mips2c') + ',' +
                    os.path.join(here, '../../build/game/bin2asm/asm'),
                    help='without --map: mips2c-translated functions are recognised by these file names (comma list)')
    a = ap.parse_args()

    wins, bad = parse_serial(a.serial)
    acc = a.vbl_offset
    for w in wins:   # field span of each window from the running vblank count
        w['f0'] = acc; acc += w['vbl'] or 0; w['f1'] = acc
    if a.fields:
        lo, _, hi = a.fields.partition('-')
        lo = int(lo); hi = int(hi) if hi else 1 << 30
        wins = [w for w in wins if w['vbl'] is not None and lo <= w['f0'] and w['f1'] <= hi]
    if a.windows:
        lo, _, hi = a.windows.partition('-')
        lo = int(lo); hi = int(hi) if hi else (lo if '-' not in a.windows else 1 << 30)
        wins = [w for w in wins if lo <= w['seq'] <= hi]
    if not wins:
        sys.exit('no complete PROF windows')
    addrs, info = load_syms(a.elf)
    secs = load_map(a.map) if a.map else load_dwarf(a.elf)
    dwarf = not a.map
    m2c = load_mips2c(a.mips2c_dir) if dwarf else set()
    libgcc = load_libgcc() if dwarf else set()
    libc = load_libc() if dwarf else set()
    fsize = {n: s for s, n in info}
    sec_starts = [s[0] for s in secs]
    ps2 = load_ps2(a.symbols)
    sdk = load_sdk(os.path.join(here, '../../src/game/sdk_map.txt'))

    fcache = {}
    def func_of(pc):
        r = fcache.get(pc)
        if r is None:
            i = bisect.bisect_right(addrs, pc) - 1
            if i < 0:
                r = ('?%08x' % pc, 0, False)
            else:
                while i > 0 and info[i][0] == 0 and re.match(r'L_\w+$', info[i][1]):
                    i -= 1   # local label of an assembly routine (newlib memcpy.S L_al4both_loop): the routine
                s, n = info[i]
                r = (n, addrs[i], not s or pc < addrs[i] + s)
            fcache[pc] = r
        return r

    def obj_of(pc):
        i = bisect.bisect_right(sec_starts, pc) - 1
        if i >= 0 and pc < secs[i][0] + secs[i][1]:
            return secs[i][2]
        return ''

    def ps2_of(name, start):
        """PS2 address: func_ name, config/symbols.txt name, else the object file's func_XXXXXXXX (marked ~)"""
        n = re.sub(r'^__(real|wrap)_', '', name)
        m = re.match(r'func_([0-9A-Fa-f]{8})$', n)
        if m:
            return '%08x' % int(m.group(1), 16)
        if n in ps2:
            return '%08x' % ps2[n]
        if secs:
            m = re.search(r'func_([0-9A-Fa-f]{8})\.c', os.path.basename(obj_of(start)))
            if m:
                return '~%08x' % int(m.group(1), 16)
        return '-'

    dm = {}
    def disp(name):
        return dm.get(name, name)

    def fclass(name, start):
        if name in IDLE_FUNCS:
            return 'idle'
        if name.startswith('dc_prof_') or name in ('prof_isr', 'dump_thread', 'tmu_start', 'tmu_stop', 'flush_line',
                                                    'add_hex', 'put', 'begin', 'frame_counts'):
            return 'profiler'
        if name in sdk:
            return 'sdk'
        if re.match(r'_ZL\d+dc_ee_\w+$', name):
            return 'mips2c'   # EE-semantics helper of the mips2c prelude (dc_ee_divf, ...) emitted out of line in a unit
        if dwarf:
            o = obj_of(start)
            if o:
                for rx, c in DWARF_CLASSES:
                    if re.search(rx, o):
                        return c
            if name.lstrip('_') in libgcc:
                return 'libgcc'
            if name.lstrip('_') in libc:
                return 'libc'   # newlib (string routines are SH assembly without DWARF: memcpy, memset, strcmp, ...)
            p2 = ps2_of(name, start).lstrip('~')
            if p2 != '-' and int(p2, 16) in m2c:
                return 'mips2c'
            if name.startswith(('_Z', '__cxa', '__gnu')) and not name.startswith('_ZN') and False:
                return 'libstdc++'
            return 'decomp'   # game code without debug info that is not a mips2c translation
        if secs:
            return classify(obj_of(start))
        return '?'

    def report(ws, title):
        tot = sum(w['samples'] for w in ws)
        ms = sum(w['t_ms'] for w in ws)
        drop = sum(w['dropped'] for w in ws)
        paused = sum(w['paused'] for w in ws)
        fn = collections.Counter(); outside = 0; fstart = {}
        for w in ws:
            for pc, n in w['pc'].items():
                name, st, inside = func_of(pc)
                fn[name] += n; fstart[name] = st
                if not inside:
                    outside += n
        cls = collections.Counter()
        for name, n in fn.items():
            cls[fclass(name, fstart[name])] += n
        excl = cls['sqcheck'] + cls['idle'] + cls['profiler']
        base = max(1, tot - excl)
        frames = sum(w['frames'] or 0 for w in ws) if all(w['frames'] is not None for w in ws) else 0
        hz = ws[0]['hz'] or 997
        def mspf(n): return n * 1000.0 / hz / frames if frames else 0.0
        print('== %s: windows %s, %.1f s, %d samples (%.0f Hz measured), dropped %d, paused %d, '
              'outside-symbol %d, bad lines %d' % (title, ','.join(str(w['seq']) for w in ws), ms / 1000.0, tot,
                                                   tot * 1000.0 / max(1, ms), drop, paused, outside, bad))
        thr = collections.Counter(); lab = {}
        for w in ws:
            for tid, (n, l) in w['thr'].items():
                thr[tid] += n; lab[tid] = l
        if frames:
            vbl = sum(w['vbl'] or 0 for w in ws)
            print('-- frames: %d rendered in %.1f s (%.1f ms/frame, %.2f vblanks/frame); non-idle CPU %.1f ms/frame'
                  % (frames, ms / 1000.0, ms / frames, vbl / frames, mspf(base)))
        print('-- threads: ' + ', '.join('%s[%d] %.1f%%' % (lab[t], t, 100.0 * n / max(1, tot)) for t, n in thr.most_common()))
        print('-- classes (%% of all samples): ' + ', '.join('%s %.1f%%' % (c, 100.0 * n / max(1, tot)) + (' %.2f ms/f' % mspf(n) if frames else '')
                                                         for c, n in cls.most_common()))
        print('-- top functions by self time (%% excl. sqcheck/idle/profiler = %d samples)' % base)
        print('%7s %6s %6s %6s  %-10s %-10s %-9s %6s %s' % ('samples', '%', 'cum%', 'ms/f', 'sh4', 'ps2', 'class', 'bytes', 'function'))
        cum = 0; rows = []
        for name, n in fn.most_common():
            c = fclass(name, fstart[name])
            if c in ('sqcheck', 'idle', 'profiler'):
                continue
            cum += n
            p2 = ps2_of(name, fstart[name])
            rows.append((name, n, c, fstart[name], p2))
            if len(rows) <= a.top:
                print('%7d %5.1f%% %5.1f%% %6.2f  %08x   %-10s %-9s %6d %s' % (n, 100.0 * n / base, 100.0 * cum / base,
                      mspf(n), fstart[name], p2, c, fsize.get(name, 0), disp(name)))
        if a.callers:
            print('-- callers via PR (top %d functions; PR = return address, exact for leaves)' % a.callers)
            pairs = collections.Counter()
            for w in ws:
                for (pc, pr), n in w['pr'].items():
                    pairs[(func_of(pc)[0], func_of(pr)[0])] += n
            for name, n, c, st, p2 in rows[:a.callers]:
                cs = [(cn, k) for (f, cn), k in pairs.items() if f == name]
                cs.sort(key=lambda x: -x[1])
                print('  %s (%d): ' % (disp(name), n) + ', '.join('%s %d' % (disp(cn), k) for cn, k in cs[:6]))
        sc = collections.Counter()
        for w in ws:
            for pr, n in w['sc'].items():
                sc[(func_of(pr)[0], pr)] += n
        if sc:   # PROF builds: strcmp calls from game code per return address (top 16 per window)
            print('-- strcmp callers (PROF SC; return address)')
            for (name, pr), n in sc.most_common(16):
                print('  %8d  %s+%x' % (n, disp(name), pr - func_of(pr)[1]))
        if a.csv:
            with open(a.csv, 'w') as f:
                f.write('function,sh4_addr,ps2_addr,class,bytes,samples,pct,ms_per_frame\n')
                for name, n, c, st, p2 in rows:
                    f.write('"%s",%08x,%s,%s,%d,%d,%.3f,%.3f\n' % (disp(name), st, p2, c, fsize.get(name, 0), n, 100.0 * n / base, mspf(n)))
        return rows

    if a.demangle:
        names = sorted({n for _, n in info})
        out = subprocess.run(['sh-elf-c++filt'], input='\n'.join(names), capture_output=True, text=True).stdout.split('\n')
        dm.update(zip(names, out))

    if a.busy:
        bs = []
        for w in wins:
            c = collections.Counter()
            for pc, n in w['pc'].items():
                name, st, _ = func_of(pc); c[fclass(name, st)] += n
            tot = sum(c.values()) - c['profiler']
            if tot <= 0: continue
            b = 100.0 * (tot - c['idle']) / tot; bs.append(b)
            fr = w['frames']
            print('busy window %d (fields %s-%s): %.1f%%%s' % (w['seq'], w['f0'], w['f1'], b,
                  ' (%d frames, %.1f ms CPU/frame)' % (fr, b / 100.0 * w['t_ms'] / fr) if fr else ''))
        if bs:
            v = sorted(bs)
            print('busy CPU (Flycast): mean %.1f%% median %.1f%% peak %.1f%% over %d windows' % (sum(v) / len(v), v[len(v) // 2], v[-1], len(v)))
        return
    if a.per_window:
        for w in wins:
            report([w], 'window %d (%s, fields %d-%d)' % (w['seq'], w['tag'], w['f0'], w['f1']))
    else:
        report(wins, 'aggregate')


if __name__ == '__main__':
    main()
