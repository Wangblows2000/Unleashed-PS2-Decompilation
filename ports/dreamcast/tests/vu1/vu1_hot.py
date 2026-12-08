#!/usr/bin/env python3
"""VU1 hot/cold code split input for tests/mem/coldsplit.py (COLD=1, docs/MEMORY_FIT.md, docs/VU1.md "Hot/cold").

usage: vu1_hot.py [--objdir build/obj/vu1] [--chunks build/vu1/chunks.json] [--keep OUT.txt] [--loaded] SERIAL...
  SERIAL    serial logs of game runs (build/run/serial.txt ...) with the dc_vu1.c trace lines:
              VU1MPG vu1c_<key> ...           first upload of a translated program (the loaded set)
              VU1MPG unknown key <k> ...      upload without a translation (a vu1c coverage bug: report it)
              VU1USE vu1c_<key> first call .. first dispatch (the executed set)
              VU1CTX run r thread t 'label' prio p imask m irq i   distinct run contexts
  --keep    write the resident set, one coldsplit name per line (vu1c_<key>), for coldsplit.py --keep
  --loaded  resident set = every chunk of a unit with an uploaded chunk (default: executed chunks only)
Prints resident/cold bytes of the VU1 function sections and the 64 KiB pages each unit's chunks span in the current
object order (coldsplit places cold sections in object order, section order within an object).  Exit status 2
when a run context cannot take a page fault (SR.IMASK != 0, inside an IRQ, or the prio-1 intc dispatcher thread):
then every program run there must be pinned, not cold.
"""
import sys, os, re, json, subprocess, argparse

PAGE = 0x10000

def sections(objdir):
    """[(object, section name, size, align)] in link order (sorted objects, section order)"""
    out = []
    for f in sorted(os.listdir(objdir)):
        if not f.endswith('.o'): continue
        p = os.path.join(objdir, f)
        r = subprocess.run(['sh-elf-readelf', '-SW', p], capture_output=True, text=True, check=True).stdout
        for l in r.splitlines():
            t = l.replace('[ ', '[').split()
            if len(t) > 10 and t[0].startswith('[') and t[1].startswith('.text.'):
                out.append((f, t[1][6:], int(t[5], 16), max(1, int(t[10]))))
    return out

def place(secs, base=0):
    """section name -> (start, end) when laid out back to back from base"""
    a, pos = base, {}
    for _, n, sz, al in secs:
        a = (a + al - 1) & ~(al - 1)
        pos[n] = (a, a + sz); a += sz
    return pos

def pages(pos, names):
    s = set()
    for n in names:
        if n in pos:
            b, e = pos[n]
            s.update(range(b // PAGE, (max(e, b + 1) - 1) // PAGE + 1))
    return s

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('serial', nargs='*')
    ap.add_argument('--objdir', default='build/obj/vu1')
    ap.add_argument('--chunks', default='build/vu1/chunks.json')
    ap.add_argument('--keep')
    ap.add_argument('--loaded', action='store_true')
    a = ap.parse_args()
    J = json.load(open(a.chunks))
    unit_of = {}
    for i, u in enumerate(J['units']):
        for c in u: unit_of.setdefault(c, i)
    secs = sections(a.objdir)
    size = {n: sz for _, n, sz, _ in secs}
    vu = {n for n in size if n.startswith('vu1c_')}
    loaded, used, unknown, ctx = set(), set(), set(), []
    for fn in a.serial:
        for l in open(fn, errors='replace'):
            m = re.match(r'VU1MPG (vu1c_[0-9a-f]{8}) ', l)
            if m: loaded.add(m.group(1)); continue
            m = re.match(r'VU1MPG unknown key ([0-9a-f]{8})', l)
            if m: unknown.add(m.group(1)); continue
            m = re.match(r'VU1USE (vu1c_[0-9a-f]{8}) ', l)
            if m: used.add(m.group(1)); continue
            m = re.match(r"VU1CTX run (\d+) thread (-?\d+) '(.*)' prio (-?\d+) imask (\d+) irq (\d+)", l)
            if m: ctx.append(m.groups())
    loaded |= used                                    # a dispatched program was uploaded (trace may start late)
    hot = set(used)
    if a.loaded:
        units = {unit_of.get(n[5:]) for n in loaded}
        hot |= {'vu1c_' + c for i in units if i is not None for c in J['units'][i]}
    miss = sorted(n for n in hot if n not in size)
    tot = sum(size[n] for n in vu); other = sum(sz for n, sz in size.items() if n not in vu)
    hb = sum(size[n] for n in hot if n in size)
    print('VU1 text: %d function sections, %d bytes (+%d bytes other .text.*)' % (len(vu), tot, other))
    print('runs: %d serial logs; uploaded %d programs, executed %d; unknown uploads %d%s' % (
        len(a.serial), len(loaded), len(used), len(unknown), (' ' + ' '.join(sorted(unknown))) if unknown else ''))
    print('resident (%s): %d sections, %d bytes; cold: %d bytes%s' % ('loaded units' if a.loaded else 'executed', len(hot), hb,
          tot - hb, ('; NOT IN OBJDIR: ' + ' '.join(miss)) if miss else ''))
    # page spans of the units in the cold layout (all VU1 sections cold; worst case for a scene's first use)
    pos = place([s for s in secs if s[1] in vu and s[1] not in hot])
    multi = [(i, u) for i, u in enumerate(J['units']) if len(u) > 1]
    span = [(len(pages(pos, ['vu1c_' + c for c in u])), i, u) for i, u in multi]
    need = sum(-(-sum(size.get('vu1c_' + c, 0) for c in u) // PAGE) for _, u in multi)
    print('cold layout: %d pages; %d multi-chunk units span %d pages (%d if each unit were contiguous)' % (
        len(pages(pos, pos)), len(multi), sum(s for s, _, _ in span), need))
    bad = []
    for r, tid, lab, prio, im, irq in ctx:
        nb = im != '0' or irq != '0' or prio == '1'
        print('context: run %s thread %s %r prio %s imask %s irq %s%s' % (r, tid, lab, prio, im, irq, '  <- cannot page: pin' if nb else ''))
        if nb: bad.append(r)
    if a.keep:
        with open(a.keep, 'w') as f: f.write(''.join(n + '\n' for n in sorted(hot)))
        print('wrote %s (%d names)' % (a.keep, len(hot)))
    sys.exit(2 if bad else 0)

if __name__ == '__main__':
    main()
