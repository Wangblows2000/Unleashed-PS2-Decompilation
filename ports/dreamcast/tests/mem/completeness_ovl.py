#!/usr/bin/env python3
"""Completeness audit, part 2 (docs/COMPLETENESS.md): the 11 code overlays and code pointers built at run time.

usage: completeness_ovl.py BUILD_DIR SLUS_ELF BIN_DIR
  BUILD_DIR  port build dir: game/{funcaddrs.txt, fnptr.c}, overlays/{fn_<NAME>.txt, patches_<NAME>.json, manifest.json,
             img/images.json}, psdata.bin;  BIN_DIR: the original PS2ROOT/BIN (MWo3 overlays)
Checks (each prints its count and rows; all static):
  O1  the object class table 0x7BFE10: every overlay address in a record is a function start of an overlay of that
      region and has a main-data patch there (dc_overlay attach rewrites the word)
  O2  main-data words that point into an overlay's text but are no function start in any overlay of the region
  O3  overlay data words that point into the main text: target linked / known but not linked / not a known start
  O4  code-built pointers (lui + addiu/ori constants) to main functions that are not linked: in overlay text and in the
      main text (sites inside linked functions)
  O5  the overlay images' own report: unresolved words, trap stubs, compile failures, unknown static initialisers"""
import sys, os, re, json, struct, bisect, collections

NAMES = ['ENM_DAY', 'ENM_NIGH', 'BEETLE', 'PHOENIX', 'MORAY', 'RAYBIRD', 'LANCER', 'DRAGOON', 'GAIA_2ND', 'GAIA_1ST', 'KEEPER']
LO, HI = 0xD0000, 0x6FF1E0
CALLEE = {16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30}

def formed(words, base, lo, hi):
    """(site, value) of lui r, H ; ... ; addiu/ori r2, r, L constants with lo <= value < hi (register-tracked, dropped
    at a write of r or, for caller-saved registers, at a call)"""
    h = {}; out = []
    for i, w in enumerate(words):
        op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31; imm = w & 0xFFFF
        if op == 0x0F: h[rt] = imm << 16; continue
        if op in (0x09, 0x0D) and rs in h:
            c = (h[rs] + (imm if op == 0x0D else (imm - 0x10000 if imm & 0x8000 else imm))) & 0xFFFFFFFF
            if lo <= c < hi and not c & 3: out.append((base + i * 4, c))
        if op == 3 or (op == 0 and w & 0x3F == 9): h = {r: v for r, v in h.items() if r in CALLEE}
        if op == 0: h.pop(rd, None)
        elif op in (8, 9, 10, 11, 12, 13, 14, 15, 0x19, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x37, 0x1A, 0x1B): h.pop(rt, None)
        if op in (2,) or (op == 0 and w & 0x3F == 8): h = {}
    return out

def main():
    b, slus, bindir = sys.argv[1:4]
    g = os.path.join(b, 'game'); ov = os.path.join(b, 'overlays')
    fa = sorted({int(l, 16) for l in open(os.path.join(g, 'funcaddrs.txt')) if l.strip()}); fas = set(fa)
    fp = open(os.path.join(g, 'fnptr.c')).read(); k = fp.index('game_funcs[]')
    linked = {int(m, 16) for m in re.findall(r'\{0x([0-9A-F]{8})u, ', fp[k:])}
    e = open(slus, 'rb').read()
    text = struct.unpack_from('<%dI' % ((HI - LO) // 4), e, 0x200)
    d = open(os.path.join(b, 'psdata.bin'), 'rb').read(); DB = 0x600000
    dw = struct.unpack('<%dI' % (len(d) // 4), d[:len(d) // 4 * 4])
    def holder(a): i = bisect.bisect_right(fa, a) - 1; return fa[i] if i >= 0 else 0
    O = {}
    for n in NAMES:
        img = open(os.path.join(os.path.expanduser(bindir), n + '.BIN'), 'rb').read()
        h = struct.unpack_from('<8I', img, 0)
        load, tsz, dsz = h[2], h[3], h[4]
        starts = {int(l, 16) for l in open(os.path.join(ov, 'fn_%s.txt' % n)) if l.strip()}
        p = json.load(open(os.path.join(ov, 'patches_%s.json' % n)))
        O[n] = dict(img=img, load=load, cstart=load + 0x40, cend=load + 0x40 + tsz, fend=load + len(img), bend=load + len(img) + h[5], starts=starts,
                    mainp={at for at, w in p['main']}, own=p['own'], region=0x8CEA00 if load < 0x983B00 else 0x983B00)
    reg = collections.defaultdict(list)
    for n, o in O.items(): reg[o['region']].append(n)
    # O1
    print('O1 class table 0x7BFE10 (stride 0x54, pointers at +0x48 / +0x4C / +0x50):')
    bad1 = 0; per = collections.Counter(); i = 0
    while True:
        r = 0x7BFE10 + 0x54 * i
        ws = [dw[(r + o - DB) // 4] for o in (0x48, 0x4C, 0x50)]
        if not (ws[0] in fas or 0x8CEA00 <= ws[0] < 0x9A6980): break
        name = d[r + 0x58 - DB:r + 0x88 - DB].split(b'\0')[0].decode('latin1')
        if 0x8CEA00 <= ws[0] < 0x9A6980:
            homes = [n for n in NAMES if all(w in O[n]['starts'] for w in ws if w)]
            patched = [n for n in homes if all((r + o) in O[n]['mainp'] for o, w in zip((0x48, 0x4C, 0x50), ws) if w)]
            per[', '.join(homes) or 'NONE'] += 1
            if not homes or homes != patched:
                bad1 += 1; print('  record %d %s: %s: starts in %s, patched by %s' % (i, name, ' '.join('%08X' % w for w in ws), homes or 'no overlay', patched or 'none'))
        i += 1
    print('  %d records; overlay classes by home overlay: %s; records without a complete home + patch: %d' % (i, dict(per), bad1))
    # O2: a value that is data / bss of another overlay of the region is a data pointer of that overlay's classes
    bad2 = collections.defaultdict(list); skipped = 0
    for a in range(0x6FF200, DB + len(dw) * 4, 4):
        w = dw[(a - DB) // 4]
        if not 0x8CEA00 <= w < 0x9A6980 or w & 3: continue
        ins = [n for n, o in O.items() if o['cstart'] <= w < o['cend']]
        if not ins or any(w in O[n]['starts'] for n in ins): continue
        if any(o['cend'] <= w < o['bend'] for o in O.values()): skipped += 1; continue
        bad2[w].append(a)
    print('O2 main-data words into overlay text that are no function start in any overlay: %d words, %d values (%d more words are data / bss addresses of another overlay of the region)'
          % (sum(map(len, bad2.values())), len(bad2), skipped))
    for w, ats in sorted(bad2.items(), key=lambda x: -len(x[1]))[:40]:
        ins = [n for n, o in O.items() if o['cstart'] <= w < o['cend']]
        mid = ['%s:func_%08X+%X' % (n, max(x for x in O[n]['starts'] if x <= w), w - max(x for x in O[n]['starts'] if x <= w)) for n in ins[:2]]
        print('  %08X x%d at %s  (%s)' % (w, len(ats), ' '.join('%08X' % x for x in ats[:4]), ' '.join(mid)))
    # O3
    c3 = collections.Counter(); rows3 = []
    for n, o in O.items():
        img = o['img']; own = {at: (w, kd) for at, w, kd in o['own']}
        for a in range(o['cend'], o['fend'] - 3, 4):
            w = struct.unpack_from('<I', img, a - o['load'])[0]
            if not LO + 8 <= w < HI or w & 3: continue
            if w in linked: c3['linked'] += 1; c3['linked, in the image patch table'] += a in own
            elif w in fas: c3['known start, NOT linked'] += 1; rows3.append((n, a, w))
            else: c3['not a known start (number / string)'] += 1
    print('O3 overlay data words with a main-text value: %s' % dict(c3))
    for n, a, w in rows3[:40]: print('  %s %08X: func_%08X not linked' % (n, a, w))
    # O4
    rows4 = []
    for n, o in O.items():
        ws = struct.unpack_from('<%dI' % ((o['cend'] - o['cstart']) // 4), o['img'], 0x40)
        for site, c in formed(ws, o['cstart'], LO + 8, HI):
            if c in fas and c not in linked: rows4.append((n, site, c))
    m4 = [(s, c) for s, c in formed(text, LO, LO + 8, HI) if c in fas and c not in linked and holder(s) in linked and holder(c - 4) != holder(s)]
    print('O4 code-built pointers to known main functions that are not linked: overlays %d, main text (sites in linked functions) %d' % (len(rows4), len(m4)))
    for n, s, c in rows4[:40]: print('  %s %08X: func_%08X' % (n, s, c))
    by = collections.defaultdict(list)
    for s, c in m4: by[c].append(s)
    for c, ss in sorted(by.items())[:60]: print('  main func_%08X built at %s' % (c, ' '.join('%08X(func_%08X)' % (s, holder(s)) for s in ss[:4])))
    # O5
    try:
        rep = json.load(open(os.path.join(ov, 'img', 'images.json'))); man = json.load(open(os.path.join(ov, 'manifest.json')))['overlays']
        fl = json.load(open(os.path.join(ov, 'fails.json')))
        print('O5 images: functions %d, unresolved words %d, trap stubs %d, compile failures %d, unknown static initialisers %d, invalid instructions %d' % (
              sum(r['functions'] for r in rep.values()), sum(r['unresolved'] for r in rep.values()), sum(len(r['traps']) for r in rep.values()),
              len(fl), sum(len(m['sinit_unknown']) for m in man.values()), sum(m['invalid'] for m in man.values())))
    except Exception as x: print('O5 image report not readable: %s' % x)

if __name__ == '__main__': main()
