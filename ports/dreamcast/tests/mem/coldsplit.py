#!/usr/bin/env python3
"""Hot/cold code split for the 16 MiB build (docs/MEMORY_FIT.md): writes a linker script that places cold game code
in a .cold output section at VMA 0x40000000 (demand-paged from disc by src/mem/dc_cold.c).

usage: coldsplit.py OBJS_LIST HOT.txt OUT.ld [--ldscript KOS.xc] [--objdir DIR ...] [--keep NAMES.txt ...] [--order ORDER.txt]
                    [--sizes OUT.tsv] [--pinned PINNED.txt | --no-pinned] [--textorder ORDER.txt --gametext BEGIN.o END.o --sections SECS.txt --hole HOLE.txt]
  OBJS_LIST  game objects (gamelink objs.list): candidates for .cold
  --objdir   more candidate objects (e.g. build/obj/vu1: function-sections, split per .text.<fn> section)
  HOT.txt    function names that must stay resident (covreport.py --hot output, one per line)
  --keep     more resident names
  --order    co-access order (tests/mem/coldorder.py make): cold objects defining a listed name are placed first in .cold in
             list order (each phase's working set packs into few 64 KiB pages); unlisted objects keep the objs.list order.
             A line "#tier NAME" (tests/mem/coldtiers.py) defines the symbol __cold_tier_NAME at the start of that tier's
             objects (src/mem/dc_cold.c: the gameplay core pages [__cold_tier_play, __cold_tier_play2) are pinned in stages);
             function sections (VU1) ranked before "#tier menu" come first after the game code, as
             [__cold_vu1_play, __cold_vu1_play_end) (pinned with the gameplay cluster too)
             and the ranked ones behind them up to __cold_vu1_more_end (read ahead in play like the event tier)
  --textorder  placement of the resident functions of the frame loop for the 8 KiB direct-mapped I-cache (src/gametext/text_order.txt,
             written by tools/prof/order_text.py from a cache simulator trace): function names, one per line.
             Native functions (.text.<name>) come first in .text, then BEGIN.o, the listed resident game
             objects, the other resident game objects (objs.list order), END.o; everything else follows in link order.
             "bss:" names are .bss objects, placed first in .bss (operand cache); "FILE.o:NAME" is a static of that object.
             "data:" names are .data / .rodata objects, placed in .hotdata right below .bss (OUT.hot.ld; "@" = operand cache index).
             "@HEX" = at that section offset, always: an item larger than its slot (sizes: --sections, tools/place.py secs)
             goes behind the list and the ones after it stay (other functions / objects fill the slot); "+NAME" follows the item before it without alignment.
             HOLE.txt: bytes of unlisted .bss to put into the padding in front of .hotdata (.bss starts on 16 KiB).
             A name that no longer exists leaves its slot empty. OUT.placed is what tools/place.py check wants of the link.
  Resident besides HOT and --pinned: the objects defining the targets of HOT names that are link-script aliases
  (gamelink syms.ld next to OBJS_LIST), and the link's definition of each C++ runtime weak symbol (RESIDENT_WEAK).
  --pinned   never-paged set (tests/mem/pinned.py: interrupt handlers + code that may run with interrupts masked);
             default src/mem/pinned.txt, always applied unless --no-pinned
Unit of placement: a game object (one translated function per file, plain .text) is cold unless it defines a hot
name; a function-sections object is split per .text.<name> section. .rodata/.data stay resident (not paged).
No unit straddles a 64 KiB .cold page boundary: the script places them at addresses computed here from each input
section's size and alignment (readelf). A unit that would cross waits while later units of the same tier that fit fill
the page's end (up to 512 looked ahead), then starts at the next page (". = ALIGN(0x10000)").
A function, its literal pool and its delay slots then lie in one page, so one frame: it never needs two pages
resident, and no code block of Flycast's dynarec spans two frames (a jsr whose delay slot is the next page's first
instruction let the dynarec bind that block's literal loads from the next page to the physical frame that page held at
compile time; after the page moved to another frame the block read whatever page the old frame held: b52 + resident
i2..i4 night 0x3C, call through page 20's word at page 19 +0xd0). A unit larger than 64 KiB starts on a page boundary.
A function-section unit (VU1 microcode, one statement each) also gets a link-time guard before its statement,
". = ((ALIGN(al) & 0xFFFF) + size > 0x10000) ? ALIGN(0x10000) : .;", so it starts on the next page whenever the link's
own location counter would make it straddle, whatever the computed placement assumed (b91: the VU1 objects were rebuilt
after this script read their section sizes; 5 VU1 programs straddled, coldcross failed). Game objects sit in sorted
farm patterns (no per-object statement): their sizes are the objs.list objects', read when objs.list changes.
Cold game objects are named through a symlink farm OUT.lnk/sNNN/<rank>_<basename> (rank = place in .cold): each run of
consecutive object statements (between tier symbols and page ALIGNs, at most SEG objects) becomes one
SORT_BY_NAME(<farm>/sNNN/*)(.text) statement, same order. ld matched one quoted statement per object in ~150 s (22k
objects); the sorted patterns take seconds (its file sort is an insertion sort: SEG bounds it). OUT.objs is OBJS_LIST
with each cold object replaced, in place, by its link: the link line keeps the command-line order (.text, .rodata,
.data placement and weak-symbol winners unchanged).
"""
import sys, os, re
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'tools'))
from place import lines

NM = 'sh-elf-nm'
READELF = 'sh-elf-readelf'
VMA = 0x40000000
SEG = 1024   # objects per farm segment (one SORT_BY_NAME pattern each)

def nm_defs(files, weak=None):
    """object -> list of (name, size) of defined text symbols, sizeless ones too (size 0: aliases such as
    _CAnalysisPad_vfunc01 = _func_005028E0, which hot.txt may name; b67 put 5 such hot objects in .cold, one of them
    holding the linked operator new). weak: dict filled with name -> [objects defining it weak, link order]"""
    out = {}
    for l in lines([NM, '-S', '--defined-only', '-A'], files, check=False):
        f, _, rest = l.partition(':')
        p = rest.split()
        if len(p) == 3: p = [p[0], '0'] + p[1:]
        if len(p) == 4 and p[2] in 'Tt':
            out.setdefault(f, []).append((p[3], int(p[1], 16)))
        elif len(p) == 4 and p[2] in 'Ww' and weak is not None:
            weak.setdefault(p[3], []).append(f)
    return out

# C++ runtime entry points the game's own objects define weak (no libstdc++ definition is linked): the link takes the
# first definition in link order (objs.list order), and that object stays resident -- every allocation of the native
# and translated C++ code runs through them (b67: both in .cold, operator delete on a tail page)
RESIDENT_WEAK = ('__Znwj', '__Znaj', '__ZdlPv', '__ZdaPv', '__ZdlPvj', '__ZdaPvj', '__ZnwjRKSt9nothrow_t', '__ZnajRKSt9nothrow_t')

def text_info(files):
    """object -> {section name: (size, alignment)} of its .text* sections (readelf, batched)"""
    out = {}; cur = out.setdefault(files[0], {}) if len(files) == 1 else None
    for l in lines([READELF, '-SW'], files, check=False):
        if l.startswith('File: '): cur = out.setdefault(l[6:].strip(), {}); continue
        p = l.replace('[ ', '[').split()
        if cur is not None and len(p) > 7 and p[0].startswith('[') and p[1].startswith('.text') and p[2] == 'PROGBITS':
            cur[p[1]] = (int(p[5], 16), int(p[-1]))
    return out

def native_sections(f):
    """(object, section) -> (size, alignment) and section -> [object] of tools/place.py secs"""
    size, where, lib, twice = {}, {}, set(), set()
    for l in open(f):
        o, sec, z, al = l.split('\t')
        if o.startswith('lib:'):                                                  # a library's object: under its own name too, unless ours has it
            if (o[4:], sec) not in size: size[o[4:], sec] = (int(z, 16), int(al)); lib.add((o[4:], sec)); where.setdefault(sec, []).append(o[4:])
            continue
        if (o, sec) in size and (o, sec) not in lib: twice.add((o, sec)); continue
        size[o, sec] = (int(z, 16), int(al)); lib.discard((o, sec)); where.setdefault(sec, []).append(o)
    return size, where, lib | twice                                              # lib: not for filling gaps

def text_order(src, order_f, gametext, resident, defs, q, secs_f, hot_ld, placed_f, hole_f, paged=()):
    """the .text and .bss statements of the KOS script with the listed functions / objects in front, the script of the
    listed .data / .rodata objects (hot_ld) and the list tools/place.py check compares the link with (see --textorder)"""
    own = {}
    for f in resident:
        for n, _ in defs.get(f, []): own.setdefault(n, f)
    size, where, lib = native_sections(secs_f) if secs_f else ({}, {}, set())
    KIND = {'t': ('.text.',), 'b': ('.bss.',), 'd': ('.data.rel.ro.local.', '.data.rel.ro.', '.data.', '.rodata.')}
    ranks = {}                                                                        # (kind, object, NAME) -> the listed numbers of its statics NAME.N
    for l in open(order_f):
        m = re.match(r'\+?(bss:|data:|)([^#@ ]+\.o):([^#@ ]+)\.(\d+)(?=\s|$)', l)
        if m: ranks.setdefault(({'bss:': 'b', 'data:': 'd', '': 't'}[m[1]], m[2], m[3]), set()).add(int(m[4]))
    def find(k, o, n):
        """(object or '', section, (size, alignment) or None) of a listed name; a static NAME.5 is also found as NAME.7"""
        for pre in KIND[k]:
            for ob in ([o] if o else where.get(pre + n, [])[:1]):
                if (ob, pre + n) in size: return o, pre + n, size[ob, pre + n]
        m = re.match(r'(.+)\.\d+$', n)
        if o and m:
            c = [s for (ob, s) in size if ob == o and any(re.match(re.escape(pre + m.group(1)) + r'\.\d+$', s) for pre in KIND[k])]
            # several of that name: GCC numbers a file's statics through, another build of it shifts all of them: the one at the same place in their order
            if len(c) > 1:
                num = lambda t: int(t.rsplit('.', 1)[1]); c.sort(key=num); w = sorted(ranks.get((k, o, m.group(1)), ()))
                c = [c[w.index(num(n))]] if len(w) == len(c) and num(n) in w else []
            if len(c) == 1: return o, c[0], size[o, c[0]]
        return o, KIND[k][0] + n, None
    items = {'t': [], 'g': [], 'b': [], 'd': []}; done = set(); last = None       # item: [offset, name, statement, size, [(statement, size, alignment) of the "+" lines]]
    late = []                                                                      # behind everything: no slot any more
    for n in (l.split('#')[0].strip() for l in open(order_f)):
        n, _, off = n.partition(' @'); fill = n[:1] == '+'; n = n[1:] if fill else n
        if not n: continue
        k = 'b' if n.startswith('bss:') else 'd' if n.startswith('data:') else 't'
        o, _, base = n[{'b': 4, 'd': 5, 't': 0}[k]:].rpartition('.o:'); o = o + '.o' if o else ''
        if k == 't' and '.text.' + base in paged:                                 # a VU program that is in .cold now: its slot is filled with others
            print('coldsplit: %s: %s is in .cold: its line is left out' % (order_f, n)); continue
        if k == 't' and '_' + n in own and not fill:
            f = own['_' + n]
            if f not in done: done.add(f); last = [int(off, 16), n, '    %s(.text)' % q(f), f, [], n]; items['g'].append(last)
            continue
        o, sec, z = find(k, o, base); st = '    *%s(%s)' % (o, sec)
        if k == 'd' and size and not z:                                               # the operand cache slot stays free
            print('coldsplit: %s: %s is in no object (renamed or gone?): left out, correct or drop its line' % (order_f, n))
            last = last if fill else [None, n, '', None, [], '']; continue          # its "+" lines go with it
        name = (o + ':' if o else '') + next(sec[len(p):] for p in KIND[k] if sec.startswith(p))   # as found: the compiler numbers statics anew
        if fill:                                                                      # a static its object does not have takes no room: the next ones follow at once
            if z or not (size and o): last[4].append((st,) + (z or (28, 4)) + (name,))
            continue
        # listed behind the first game object and none itself: a translated function since replaced by a native one. Its
        # offset lies among the game objects; kept, it would leave everything in between empty (17 KiB in one case)
        last = [int(off, 16) if off else None, n, st, z[0] if z else None, [], name]
        if k == 't' and items['g'] or not off: late.append(last)
        else: items[k].append(last)
    z = text_info([i[3] for i in items['g']])
    for i in items['g']: i[3] = sum(s for s, _ in z.get(i[3], {}).values())
    # An item keeps its offset whatever happens to the ones in front: one that outgrew its slot goes behind the list (first
    # its small "+" functions, then itself). Before, every item behind it moved: 359 of 457 were off by up to 4.5 KiB
    out = []; gone = []
    first_g = items['g'][0][0] - 32 if items['g'] else None                       # 32: the marker BEGIN.o
    for k in 'tgbd':
        l = items[k]; keep = []
        for a, b in zip(l, l[1:]):
            if b[0] <= a[0]: sys.exit('coldsplit: %s: %s @%x is not behind %s @%x' % (order_f, b[1], b[0], a[1], a[0]))
        for x, i in enumerate(l):
            end = l[x + 1][0] if x + 1 < len(l) else {'t': first_g, 'd': 0x4000}.get(k)
            if end is not None and i[3] is not None and i[0] + i[3] > end:
                if k == 'd': sys.exit('coldsplit: %s: %s has %d bytes now, its slot @%x has %d: give it more room there (tools/prof/order_text.py --data)' % (order_f, i[1], i[3], i[0], end - i[0]))
                gone.append('%s %d>%d' % (i[1], i[3], end - i[0])); late += [i] if k in 't' else []; continue
            pos = i[0] + (i[3] or 0); f = []; at = []
            for st, sz, al, key in i[4]:
                p = -(-pos // al) * al
                if end is None or p + sz <= end: f.append(st); pos = p + sz; at.append((key, p, sz))
                elif k == 'd': sys.exit('coldsplit: %s: the objects packed behind %s @%x do not fit in front of @%x' % (order_f, i[1], i[0], end))
            i[4] = f; i += [pos, at]; keep.append(i)
        items[k] = keep
    # What a slot left empty (its item outgrew it, or is gone) is filled again, or the memory is lost: with the functions that lost
    # their slots, then with unlisted ones, the largest that fits first; .bss likewise; between the game objects only game objects
    used = {i[2].strip() for v in items.values() for i in v} | {st.strip() for v in items.values() for i in v for st in i[4]}
    names = {u.split('(')[1][:-1] for u in used if u.startswith('*(')}
    def spare(pre): return [('    *%s(%s)' % t, z, al) for t, (z, al) in size.items() if t[1].startswith(pre) and t not in lib and z >= 32 and al <= 32
                            and '*%s(%s)' % t not in used and t[1] not in names and not re.match(r'vu[01]_gen|dc_gametext|dc_psmem', t[0])]
    lost = [(i[2], i[3], 32) for i in late if i[3]]; st_lost = {c[0].strip() for c in lost}
    g = [f for f in resident if '%s(.text)' % q(f) not in used] if items['g'] else []; z = text_info(g); filled = 0
    for k, cand in (('t', lost), ('t', [c for c in spare('.text.') if c[0].strip() not in st_lost]), ('b', spare('.bss.')),
                    ('g', [('    %s(.text)' % q(f), sum(s for s, _ in z[f].values()), max(al for _, al in z[f].values())) for f in g if z.get(f) and len(z[f]) == 1])):
        cand.sort(key=lambda c: (-c[1], c[0]))
        for i, end in sorted(((i, n[0]) for i, n in zip(items[k], items[k][1:]) if i[3]), key=lambda x: x[0][6] - x[1]):
            if end - i[6] < 96: break                                              # a free line or two behind an item stays
            for c in cand[:]:
                x = -(-i[6] // c[2]) * c[2]
                if c[1] and x + c[1] <= end: cand.remove(c); used.add(c[0].strip()); i[4] += ['    . = ALIGN(%d);' % c[2], c[0]]; i[6] = x + c[1]; filled += c[1]
                if end - i[6] < 32: break
    late = [i for i in late if i[2].strip() not in used]
    dst = {k: [s for i in items[k] for s in ['    . = 0x%x;' % i[0], i[2]] + i[4]] for k in items}
    text = ['    /* coldsplit.py --textorder: %d native functions, %d game objects */' % (len(items['t']), len(items['g'])),
            '    *_kos_startup.o(.text .text.*)'] + dst['t']                       # _start: 1ST_READ.BIN is entered at its first byte
    text += ['    . = ALIGN(32);', '    %s(.text .text.*)' % q(gametext[0])] + dst['g']
    text += [s for s in ('    %s(.text)' % q(f) for f in resident) if s.strip() not in used]
    text += ['    %s(.text .text.*)' % q(gametext[1])] + [s for i in late for s in ('    . = ALIGN(32);', i[2])]
    # .text grows by the alignment of the listed functions; the script's empty .sub0-.sub9 (unused I-cache-sized overlays)
    # align the end of .text to 8 KiB: that padding goes instead
    ic = 'ICACHE_SIZE = 0x2000 ;'
    if src.count(ic) != 1: sys.exit('coldsplit: --textorder: the linker script has no ' + ic)
    src = src.replace(ic, 'ICACHE_SIZE = 32 ;')
    for st, new in (('    *(.text .stub .text.* .gnu.linkonce.t.*)\n', text),
                    # the page-aligned objects first (16 KiB scratchpad, 4 KiB text page): no padding in front of them
                    ('   *(.dynbss)\n', ['    *dc_psmem.o(.bss.spr*)', '    *dc_psmem.o(.bss.text_page_data)'] + dst['b'])):
        if src.count(st) != 1: sys.exit('coldsplit: --textorder: the linker script has no single statement ' + st.strip())
        src = src.replace(st, '\n'.join(new) + '\n' + st)
    # .hotdata: the listed .data / .rodata objects between .got and .bss, ending on the 16 KiB boundary where .bss starts
    # (dc_psmem.c's scratchpad aligns it). "@" = operand cache index, so it holds for every size of .text, .rodata and
    # .data; the gap in front is the padding .bss had in front of it. A script of its own with INSERT (-T, the KOS script
    # as -dT): its patterns are matched before the general *(.data.*) and *(.rodata.*)
    lo = items['d'][0][0] if items['d'] else 0x4000
    # .holebss: unlisted .bss objects (as zeroes in the image) in the padding in front of it, as many bytes as HOLE.txt says:
    # tools/place.py check measures what the link left free and, more than 2 KiB, writes the number that fits (exit 3: again)
    want = int(open(hole_f).read()) if hole_f and os.path.exists(hole_f) else 0; hole = []; pos = 4
    for (ob, sec), (sz, al) in sorted(size.items(), key=lambda t: (-t[1][0], t[0])):
        st = '*%s(%s)' % (ob, sec)
        if not sec.startswith('.bss.') or (ob, sec) in lib or sz < 32 or al > 32 or st in used or sec in names or ob == 'dc_psmem.o': continue
        x = -(-pos // al) * al
        if x + sz <= want: hole.append('    ' + st); pos = x + sz
    with open(hot_ld, 'w') as f:
        if hole: f.write('/* %d .bss objects in the padding of .bss: %d of %d bytes */\nSECTIONS\n{\n  .holebss :\n  {\n    LONG(0)\n%s\n  }\n}\nINSERT AFTER .got;\n' % (len(hole), pos, want, '\n'.join(hole)))
        f.write('/* coldsplit.py --textorder: %d .data / .rodata objects */\nSECTIONS\n{\n  .hotdata (ALIGN(. + 0x%x, 0x4000) - 0x%x) :\n  {\n' % (len(items['d']), 0x4000 - lo, 0x4000 - lo))
        for i in items['d']: f.write('\n'.join(['    . = 0x%x;' % (i[0] - lo), i[2]] + i[4]) + '\n')
        f.write('    . = 0x%x;\n  }\n}\nINSERT AFTER .%s;\n' % (0x4000 - lo, 'holebss' if hole else 'got'))
    with open(placed_f, 'w') as f:
        for g in gone: f.write('x %s\n' % g.replace('>', '/'))
        for k in 'tgbd':
            for i in items[k]:
                f.write('%s %s %x %s\n' % (k, i[5], i[0], '-' if i[3] is None else i[3]))
                for n, p, z in i[7] if k in 'bd' else []: f.write('%s %s %x %s\n' % (k, n, p, z))     # the small ones packed behind it
    print('coldsplit: --textorder: %d native functions, %d game objects, %d .bss, %d data objects placed; %d bytes in empty slots; %d outgrew theirs%s'
          % (len(items['t']), len(items['g']), len(items['b']), len(items['d']), filled, len(gone), ': ' + ', '.join(gone) if gone else ''))
    return src

def main():
    a = sys.argv[1:]
    def opt(name, multi=False):
        vals = []
        while name in a:
            i = a.index(name); vals.append(a[i + 1]); del a[i:i + 2]
        return vals if multi else (vals[0] if vals else None)
    ldscript = opt('--ldscript') or os.path.join(os.environ.get('KOS_BASE', '/opt/toolchains/kos'), 'utils/ldscripts/shlelf.xc')
    objdirs = opt('--objdir', True); keeps = opt('--keep', True); sizes_out = opt('--sizes')
    order_f = opt('--order')
    textorder = opt('--textorder')
    secs_f = opt('--sections'); hole_f = opt('--hole')
    gametext = None
    if '--gametext' in a: i = a.index('--gametext'); gametext = a[i + 1:i + 3]; del a[i:i + 3]
    nopin = '--no-pinned' in a
    if nopin: a.remove('--no-pinned')
    pinned = opt('--pinned') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'mem', 'pinned.txt')
    if not nopin:
        if not os.path.exists(pinned): sys.exit('coldsplit: pinned list %s missing (tests/mem/pinned.py), or pass --no-pinned' % pinned)
        keeps.append(pinned)
    objs_list, hot_txt, out_ld = a
    hot = {l.strip() for l in open(hot_txt) if l.strip()}
    for k in keeps: hot |= {l.strip() for l in open(k) if l.strip()}
    files = [f for f in open(objs_list).read().split() if f.endswith('.o')]
    fs_files = []
    for d in objdirs:
        for root, _, fs in os.walk(d):
            fs_files += sorted(os.path.join(root, f) for f in fs if f.endswith('.o'))
    # hot / pinned names that are link-script aliases (gamelink syms.ld "_CAnalysisPad_vfunc01 = _func_005028E0;"): the
    # object defines the target only, so the target is the hot name (b67: 5 hot.txt aliases left their objects in .cold)
    syms_ld = os.path.join(os.path.dirname(os.path.abspath(objs_list)), 'syms.ld')
    if os.path.exists(syms_ld):
        for l in open(syms_ld):
            m = re.match(r'\s*(\S+)\s*=\s*(_[A-Za-z_][\w.$]*)\s*;', l)
            if m and m.group(1) in hot: hot.add(m.group(2))
    weak = {}
    defs = nm_defs(files, weak)
    strong = {n for d in defs.values() for n, _ in d}
    rt = {w[0] for n, w in weak.items() if n in RESIDENT_WEAK and n not in strong}   # the link's (first) definition
    hot |= set(RESIDENT_WEAK)                    # a strong definition (none linked in b67) stays resident too
    cold_files, hot_b, cold_b = [], 0, 0
    for f in files:
        d = defs.get(f, [])
        sz = sum(s for _, s in d)
        if not d or f in rt or any(n in hot for n, _ in d): hot_b += sz
        else: cold_files.append(f); cold_b += sz
    if order_f:
        rank, tiers = {}, []
        for i, l in enumerate(open(order_f)):
            if l.startswith('#tier '): tiers.append((i, l.split()[1]))
            elif l.strip(): rank.setdefault(l.strip(), i)
        big = 1 << 30
        key = {f: min((rank[n] for n, _ in defs.get(f, []) if n in rank), default=big) for f in cold_files}
        cold_files.sort(key=lambda f: key[f])      # stable: unlisted objects keep the objs.list order
        print('coldsplit: --order %s: %d of %d cold objects placed by co-access order' % (order_f, sum(1 for f in cold_files if key[f] != big), len(cold_files)))
    cold_secs = []; info = text_info(cold_files + fs_files)
    for f in fs_files:
        for sec, (sz, _) in info.get(f, {}).items():
            name = sec[len('.text.'):] if sec.startswith('.text.') else None
            if name is None or name in hot or ('_' + name) in hot or sz == 0: hot_b += sz   # nm names carry the SH '_' prefix
            else: cold_secs.append((f, sec)); cold_b += sz
    menu_rank = next((i for i, t in tiers if t == 'menu'), 1 << 30) if order_f else 1 << 30
    srank = lambda fs: min(rank.get('_' + fs[1][6:], 1 << 30), rank.get(fs[1][6:], 1 << 30)) if order_f else 1 << 30
    if order_f:   # function sections (VU1) in co-access order too; they stay after __cold_game_end
        cold_secs.sort(key=srank)
        have = {n for d in defs.values() for n, _ in d} | {'_' + x[6:] for _, x in cold_secs} | {x[6:] for _, x in cold_secs}
        stale = [n for n in rank if n not in have]     # an order made from another tree: its functions are placed nowhere
        if stale: print('coldsplit: --order %s: %d of %d names are in no object (link aliases, functions now native, or an old list): %s%s' % (order_f, len(stale), len(rank), ' '.join(stale[:5]), ' ..' if len(stale) > 5 else ''))
    q = lambda s: '"' + s + '"'
    pos, pads, pad_b, moved = VMA, 0, 0, 0
    LOOK = 512                                   # units looked ahead (same tier) to fill the end of a page
    def segment(units, out):
        """place units (file, section) in order; a unit that would straddle a page boundary waits while later units of
        the segment that fit fill the page's end, then starts on the next page"""
        nonlocal pos, pads, pad_b, moved
        units = [(f, sec) + info.get(f, {}).get(sec, (0, 1)) for f, sec in units]
        al_up = lambda x, al: (x + al - 1) & ~(al - 1)
        fits = lambda u: not u[2] or (al_up(pos, u[3]) & 0xFFFF) + u[2] <= 0x10000 or not (al_up(pos, u[3]) & 0xFFFF)
        def page_start(u):
            """a unit computed to start a page gets ". = ALIGN(0x10000)" before it (before the tier symbols just emitted):
            the link's own location counter is set to the page start there. --gc-sections drops unreferenced cold units
            (b56: 58 of them, 1488 B, small destructor/family stubs), so the link's counter runs below the computed one;
            re-aligned at every page start, each unit then ends at or below its computed end, inside its page (b56
            without this: 49 functions straddled)"""
            if not u[2] or al_up(pos, u[3]) & 0xFFFF: return
            k = len(out)
            while out[k - 1].startswith('    __cold_'): k -= 1
            if out[k - 1] != '    . = ALIGN(0x10000);': out.insert(k, '    . = ALIGN(0x10000);')
        def guard(u):
            """link-time straddle guard for a function-section unit (its own statement): the link's counter decides"""
            if u[1] != '.text' and u[2]:
                out.append('    . = ((ALIGN(%d) & 0xFFFF) + %d > 0x10000) ? ALIGN(0x10000) : .;' % (u[3], u[2]))
        while units:
            u = units[0]
            if not fits(u):
                j = next((j for j in range(1, min(len(units), LOOK)) if units[j][2] and fits(units[j])), 0)
                if j:
                    v = units.pop(j); page_start(v); pos = al_up(pos, v[3]) + v[2]; moved += 1
                    guard(v); out.append('    %s(%s)' % (q(v[0]), v[1])); continue
                k = len(out)                      # before the tier / range symbols just emitted: they name the new page
                while out[k - 1].startswith('    __cold_'): k -= 1
                out.insert(k, '    . = ALIGN(0x10000);'); pads += 1; pad_b += 0x10000 - (al_up(pos, u[3]) & 0xFFFF)
                pos = al_up(pos, 0x10000)
            units.pop(0); page_start(u)
            if u[2]: pos = al_up(pos, u[3]) + u[2]
            guard(u); out.append('    %s(%s)' % (q(u[0]), u[1]))
    body = ['  /* coldsplit.py: %d objects + %d sections cold (%d bytes), %d bytes hot */' % (len(cold_files), len(cold_secs), cold_b, hot_b),
            '  .cold 0x%08x : AT(0x%08x)' % (VMA, VMA), '  {', '    __cold_start = .;']
    seg, tier_at = [], []
    for f in cold_files:
        if order_f and tiers and key[f] > tiers[0][0]:
            segment(seg, body); seg = []
            while tiers and key[f] > tiers[0][0]:
                t = tiers.pop(0)[1]; body.append('    __cold_tier_%s = .;' % t); tier_at.append((t, pos))
        seg.append((f, '.text'))
    segment(seg, body)
    body += ['    __cold_tier_%s = .;' % t for _, t in (tiers if order_f else [])]
    tier_at += [(t, pos) for _, t in (tiers if order_f else [])]
    # game objects first, then the function-sections objects (VU1): [__cold_start, __cold_game_end) is game code only
    # (asynchronous EE preemption range, src/platform/dc_ps2k_thread.c, docs/ABI_AUDIT.md section 34)
    body += ['    __cold_game_end = .;']
    pos_game = pos
    # [__cold_vu1_play, __cold_vu1_play_end) = the VU1 microcode ranked in the gameplay tiers (before "#tier menu"): the
    # programs a play runs that have no native version (dc_vu1_natives), read and pinned at the play start (dc_cold.c
    # first_pages). They start a page if they would cross one: each page of theirs is a frame of every play
    vplay = [fs for fs in cold_secs if srank(fs) < menu_rank]
    vb = sum(info.get(f, {}).get(sec, (0, 1))[0] + 31 & ~31 for f, sec in vplay)
    if (pos & 0xFFFF) + vb > 0x10000 >= vb: body.append('    . = ALIGN(0x10000);'); pos = (pos | 0xFFFF) + 1
    print('coldsplit: VU1 microcode of the plays: %d programs, %d B from page %.2f' % (len(vplay), vb, (pos - VMA) / 65536.0))
    body += ['    __cold_vu1_play = .;']
    segment(vplay, body)
    body += ['    __cold_vu1_play_end = .;']
    # up to __cold_vu1_more_end: the programs ranked behind "#tier menu" (stages and bosses that run them translated); dc_cold.c reads them ahead in play
    segment([fs for fs in cold_secs if menu_rank <= srank(fs) < 1 << 30], body)
    body += ['    __cold_vu1_more_end = .;']
    segment([fs for fs in cold_secs if srank(fs) >= max(menu_rank, 1 << 30)], body)
    if tier_at: print('coldsplit: tiers start at .cold page ' + ', '.join('%s %.2f' % (t, (a - VMA) / 65536.0) for t, a in tier_at)
                      + '; game code ends at %.2f' % ((pos_game - VMA) / 65536.0))
    print('coldsplit: no unit straddles a 64 KiB page: %d units moved up to fill page ends (same tier), %d page starts '
          'moved, %d bytes of padding (computed end %#x)' % (moved, pads, pad_b, pos))
    # static constructors of the cold objects (GCC puts them into .text.startup, the statements above name .text): run once at boot. A
    # pinned or hot object is not linked through the farm and keeps its own resident. They share one page; coldcross.py stops a link
    # in which they outgrow it
    body += ['    . = ALIGN(0x10000);', '    *.lnk/*(.text.startup .text.startup.*)']
    # tables that are read almost never (.coldro: gamelink's game_funcs), behind all code
    body += ['    . = ALIGN(0x10000);', '    *(.coldro .coldro.*)', '    . = ALIGN(0x10000);', '    __cold_end = .;', '  }', '  . = LOAD_OFFSET;']
    # link farm: runs of game-object statements -> one sorted pattern per segment (same order: rank = emission order)
    base = out_ld[:-3] if out_ld.endswith('.ld') else out_ld
    farm, objs_out = os.path.abspath(base + '.lnk'), base + '.objs'
    if os.path.exists(out_ld): os.unlink(out_ld)   # an interrupted farm update never leaves a script that looks current
    stmt = {'    %s(.text)' % q(f): f for f in cold_files}   # game-object statements (VU1 ones name .text.<fn>)
    want, link, out, run, nseg = {}, {}, [], [], 0
    def close_run():
        nonlocal nseg
        for k in range(0, len(run), SEG):
            for f in run[k:k + SEG]:
                name = 's%03d/%06d_%s' % (nseg, len(link), os.path.basename(f))
                want[name] = os.path.abspath(f); link[f] = os.path.join(farm, name)
            out.append('    SORT_BY_NAME(%s/s%03d/*)(.text)' % (farm, nseg)); nseg += 1
        run.clear()
    for l in body:
        f = stmt.get(l)
        if f is not None: run.append(f)
        else: close_run(); out.append(l)
    close_run(); body = out
    have = {}   # farm update: only changed links are rewritten; stale ones and empty segment directories removed
    if os.path.isdir(farm):
        for d in os.scandir(farm):
            if d.is_dir(follow_symlinks=False):
                for e in os.scandir(d.path): have[d.name + '/' + e.name] = e.path
    new = 0
    for name, p in have.items():
        if want.get(name) is None or not os.path.islink(p) or os.readlink(p) != want[name]: os.unlink(p)
        else: want[name] = None
    for name, tgt in want.items():
        if tgt is None: continue
        os.makedirs(os.path.join(farm, os.path.dirname(name)), exist_ok=True)
        os.symlink(tgt, os.path.join(farm, name)); new += 1
    if os.path.isdir(farm):
        for d in os.scandir(farm):
            if d.is_dir(follow_symlinks=False) and not os.listdir(d.path): os.rmdir(d.path)
    lines = open(objs_list).read().split('\n')   # link line: OBJS_LIST, cold objects named by their link in place
    open(objs_out + '.tmp', 'w').write('\n'.join(link.get(l, l) for l in lines)); os.replace(objs_out + '.tmp', objs_out)
    src = open(ldscript).read()
    anchor = '. = LOAD_OFFSET;\n'
    i = src.index(anchor) + len(anchor)
    if textorder:
        src = text_order(src, textorder, gametext, [f for f in files if f not in link], defs, q, secs_f, out_ld[:-3] + '.hot.ld', out_ld[:-3] + '.placed', hole_f, {sec for _, sec in cold_secs})
        i = src.index(anchor) + len(anchor)
    open(out_ld + '.tmp', 'w').write(src[:i] + '\n'.join(body) + '\n' + src[i:]); os.replace(out_ld + '.tmp', out_ld)
    print('coldsplit: hot %d bytes, cold %d bytes (%d objects in %d farm segments, %d sections) -> %s, %s (%d links rewritten)'
          % (hot_b, cold_b, len(cold_files), nseg, len(cold_secs), out_ld, objs_out, new))
    if sizes_out:
        with open(sizes_out, 'w') as f: f.write('hot\t%d\ncold\t%d\n' % (hot_b, cold_b))

if __name__ == '__main__':
    main()
