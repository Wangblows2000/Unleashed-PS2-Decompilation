#!/usr/bin/env python3
"""Game file buffers in RAM: which AFS entries a boot loads, and their size on PS2 vs DC (read only).

usage: ram_report.py ASSETS DC.AFS SERIAL [--caller 0x8cba095e] [--out CSV] [--leaves N]
SERIAL: a flycast serial log with HEAP_ALLOC lines (`HEAP_ALLOC TEMP 0x69000 -> 0x01043640 (caller 0x8cba095e)`).
The file loader allocates ADXF_GetFsizeSct x 2048 bytes, so each allocation by --caller is matched to the AFS
entries whose DC load size (manifest.csv ram_dc_bytes, from manifest_conversions.py) equals it. Entries that share one
extent (language / duplicate aliases) count as one candidate; a size several entries share lists them all. A boot built
with ADXFTRACE=1 (-DDC_ADXF_TRACE) logs `ADXF T .. openafs ID HANDLE ..` and `ADXF T .. read HANDLE .. buf ADDR`: an
allocation whose address is the buf of a later read is then resolved to that file id ('traced'). For each candidate that is larger on DC, the DC entry and the original
it carries are decoded and compared leaf by leaf: the --leaves largest growths are listed with the original SVR pixel
format (svr.header pf/df) and size. --out writes one row per allocation and candidate.
"""
import csv, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_langalias import decode, leaves
import svr

def main(a):
    assets, afs_path, serial = a[0], a[1], a[2]
    opt = lambda k, d: a[a.index(k) + 1] if k in a else d
    caller = opt('--caller', '0x8cba095e').lower(); out = opt('--out', None); nleaf = int(opt('--leaves', '6'))
    man = {}
    for r in csv.DictReader(open(os.path.join(assets, 'manifest.csv'), newline='')):
        if r['source'] == 'afs': man[int(r['afs_index'])] = r
    if 'ram_dc_bytes' not in next(iter(man.values())): sys.exit('manifest.csv has no RAM columns: run manifest_conversions.py first')
    f = open(afs_path, 'rb'); f.seek(4); n = struct.unpack('<I', f.read(4))[0]
    tab = [struct.unpack('<II', f.read(8)) for _ in range(n)]
    by_ext = {}
    for i in range(n): by_ext.setdefault(tab[i], []).append(i)
    by_size = {}
    for e, ids in by_ext.items(): by_size.setdefault(int(man[ids[0]]['ram_dc_bytes']), []).append(ids)
    lrows = list(csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv'))))
    lang = {int(r['to_index']): int(r['from_index']) for r in lrows}
    english = {int(r['from_index']): int(r['to_index']) for r in lrows if r['lang_code'] == '1'}
    content_id = lambda i: english.get(lang.get(i, i), lang.get(i, i))
    raw_dir = os.path.join(assets, 'extracted', 'oneps2', 'raw')
    raw_name = {int(x[:4]): x for x in os.listdir(raw_dir) if x[:4].isdigit()}

    allocs = []; boot = 0; handle = {}; reads = []           # reads: (line, buf address, file id)
    for ln, line in enumerate(open(serial, errors='replace')):
        if 'UNLEASHED-DC: platform init ok' in line: boot += 1
        m = re.search(r'HEAP_ALLOC (\w+) 0x([0-9A-Fa-f]+) -> 0x([0-9A-Fa-f]+) \(caller (0x[0-9a-fA-F]+)\)', line)
        if m and m.group(4).lower() == caller: allocs.append((boot, m.group(1), int(m.group(2), 16), int(m.group(3), 16), ln))
        m = re.search(r'ADXF T \d+ openafs (-?\d+) (\S+) ', line)
        if m: handle[m.group(2)] = int(m.group(1))
        m = re.search(r'ADXF T \d+ read (\S+) pos \d+ sct \d+ buf (?:0x)?([0-9A-Fa-f]+)', line)
        if m and m.group(1) in handle: reads.append((ln, int(m.group(2), 16), handle[m.group(1)]))
    def traced(addr, ln):
        for rl, buf, fid in reads:
            if rl > ln and buf & 0x1FFFFFFF == addr & 0x1FFFFFFF: return fid
        return None
    rows = []; tot = {}
    print(f'{len(allocs)} allocations by caller {caller} in {os.path.basename(serial)} ({max(1, boot)} boot(s)), '
          f'{len(reads)} traced AFS reads')
    def leaf_growth(i):
        dc = dict(leaves(decode(f, *tab[i])))
        orig = dict(leaves(open(os.path.join(raw_dir, raw_name[content_id(i)]), 'rb').read()))
        grow = sorted(((len(dc.get(q, b'')) - len(v), q, v) for q, v in orig.items() if q in dc), reverse=True)[:nleaf]
        for g, q, v in grow:
            if g <= 0: break
            fmt = ''
            if v[:4] == b'GBIX':
                try: pf, df, w, h, _, _ = svr.header(v); fmt = f'svr pf {pf:#04x} df {df:#04x} {w}x{h}'
                except Exception: fmt = 'svr ?'
            print(f'          {g:+8}  {q[:60]:60} {len(v):7} -> {len(dc[q]):7}  {fmt}')
    shown = set()
    for k, (b, stack, size, addr, ln) in enumerate(allocs):
        cands = by_size.get(size, []); fid = traced(addr, ln) if reads else None
        if fid is not None and 0 <= fid < n: cands = [by_ext[tab[fid]]]
        print(f'boot {b} {stack:6} {size:#9x}  ' + (f'traced id {fid}' + ('' if int(man[fid]['ram_dc_bytes']) == size else
              f' (its DC load size {int(man[fid]["ram_dc_bytes"]):#x} differs)') if fid is not None and 0 <= fid < n else
              'no AFS entry of this DC size' if not cands else 'unique' if len(cands) == 1 else
              f'{len(cands)} candidates (same load size)'))
        for ids in cands:
            i = ids[0]; p, d = int(man[i]['ram_ps2_bytes']), int(man[i]['ram_dc_bytes'])
            print(f'      id {i:4} {man[i]["original_path"][:38]:38}{" +%d alias" % (len(ids) - 1) if len(ids) > 1 else "":10} PS2 {p:8} DC {d:8} {d - p:+8}')
            if d > p and i not in shown: shown.add(i); leaf_growth(i)
            rows.append([k, b, stack, size, i, man[i]['original_path'], p, d, d - p, len(cands), int(fid is not None)])
        if b == 1 and cands:
            ds = [int(man[ids[0]]['ram_dc_bytes']) - int(man[ids[0]]['ram_ps2_bytes']) for ids in cands]
            tot.setdefault(stack, [0, 0]); tot[stack][0] += min(ds); tot[stack][1] += max(ds)
    for st, (lo, hi) in sorted(tot.items()):
        print(f'boot 1 {st}: DC - PS2 over these allocations {lo:+d} .. {hi:+d} bytes (range over same-size candidates)')
    if out:
        with open(out, 'w', newline='') as g:
            w = csv.writer(g); w.writerow(['alloc', 'boot', 'stack', 'size', 'afs_id', 'name', 'ram_ps2_bytes', 'ram_dc_bytes', 'delta', 'n_candidates', 'traced'])
            w.writerows(rows)

if __name__ == '__main__':
    main(sys.argv[1:])
