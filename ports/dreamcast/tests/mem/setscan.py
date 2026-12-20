#!/usr/bin/env python3
"""Which stages place which object classes (docs/COMPLETENESS.md section 6): the stage set data against the class
table 0x7BFE10.

usage: setscan.py PSDATA_BIN UNPACKED_DIR [CLASS ...]
  UNPACKED_DIR  assets/extracted/oneps2/unpacked (set_stageNNN.one.d/stageNNN.one.d/area_X.set, one per stage area)
  CLASS         class names or hex ids to report (default: every class no stage places, and the totals)
Set file (little endian): +0 u32 whose bits 8..23 are the object count N; +0x10 N x {u32 offset, u32 size}; each object
record holds its class id at +4 (the engine looks it up with func_001F84C0: class record id at +0x44, name at +0x58).
Stage number NNN -> stage id as tests/stage/stage_pad.py: day 0x06 + 6 * area + k for no = 11 + 10 * area + k, night
0x30 + 6 * area + k for no = 111 + 10 * area + k, test stages 0x00-0x05 = no 1-6."""
import sys, os, re, struct, collections

def stage_id(no):
    if 1 <= no <= 6: return no - 1
    for base, first in ((0x06, 11), (0x30, 111)):
        a, k = divmod(no - first, 10)
        if 0 <= a <= 6 and 0 <= k <= 5: return base + 6 * a + k
    return None

def main():
    psd, root, *want = sys.argv[1:]
    d = open(psd, 'rb').read(); B = 0x600000
    ids = {}
    for i in range(145):
        r = 0x7BFE10 + 0x54 * i
        ids[struct.unpack_from('<I', d, r + 0x44 - B)[0]] = d[r + 0x58 - B:r + 0x88 - B].split(b'\0')[0].decode('latin1')
    byname = {v: k for k, v in ids.items()}
    sel = [byname[w] if w in byname else int(w, 16) for w in want]
    place = collections.defaultdict(collections.Counter); stages = set(); total = 0; unknown = collections.Counter()
    for dp, _, fs in os.walk(root):
        for f in fs:
            if not f.endswith('.set'): continue
            m = re.search(r'set_stage(\d+)\.one', dp)
            if not m: continue
            no = int(m.group(1)); stages.add(no)
            b = open(os.path.join(dp, f), 'rb').read()
            if len(b) < 16: continue
            for k in range((struct.unpack_from('<I', b, 0)[0] >> 8) & 0xFFFF):
                off = struct.unpack_from('<I', b, 0x10 + 8 * k)[0]
                if off + 8 > len(b): continue
                cid = struct.unpack_from('<I', b, off + 4)[0]; total += 1
                if cid not in ids: unknown[cid] += 1
                place[cid][(no, f[:-4])] += 1
    print('setscan: %d stages, %d objects, %d with an id outside the class table %s' % (len(stages), total, sum(unknown.values()),
          ' '.join('%08X' % x for x in unknown)))
    if not sel:
        print('classes no stage places: ' + ' '.join(n for i, n in ids.items() if i not in place))
        return
    for cid in sel:
        per = collections.defaultdict(list)
        for (no, area), n in sorted(place[cid].items()): per[no].append('%s x%d' % (area, n))
        print('%s (id %08X): %d objects in %d stages' % (ids.get(cid, '?'), cid, sum(place[cid].values()), len(per)))
        for no, ar in sorted(per.items()):
            sid = stage_id(no)
            print('  stage%03d  id %s  %s' % (no, '0x%02X' % sid if sid is not None else '-', ', '.join(ar)))

if __name__ == '__main__': main()
