#!/usr/bin/env python3
"""Structural diff of the Dreamcast ONEPS2.AFS against the original (docs/ABI_AUDIT.md section 23): every place where
the asset pipeline (assets/tools/build_dc_afs.py and its --plugin leaf converters) changes a layout that the game's
own walkers read.

Pairs DC id X with the raw id whose data it stores (X itself, or for a language base id its lang-1 target,
assets/afs_langremap.csv), decodes both (DCZ1 / DCZ2 / raw) and walks them in parallel:
- one. containers (func_000FD750 semantics: every entry whose name holds ".one"/".ONE" is parsed at its offset,
  whatever its size): same count / names / order; every entry's data inside the container; offsets 32-aligned;
  a size-0 entry reads as an empty header (count 0) like the original; nested containers recursively;
- leaves: identical bytes, or per converter:
  .svr (pvrtex / buttons / vmutext): the GBIX/PVRT header the original texture code reads is unchanged up to the
       payload (svr.header offset), except where buttons / vmutext substitute the whole leaf (listed separately);
  .nep (pvrtex.leaf_nep): func_000DD850 chunk walk by the total field: same chunk count, types and header sizes,
       non-texture chunks byte-identical, totals 32-aligned, the end chunk identical;
  .dat (aica): same size; the first differing byte is reported (the DTPK SPU sample region);
  other: any difference is reported.
usage: ~/src/venv/bin/python tools/audit/afs_layout.py [DC.AFS] [RAW.AFS] [--out FILE]
Output: build-abi/afs_layout.txt (one line per finding); summary on stdout."""
import os, sys, struct, zlib, csv, collections
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'assets', 'tools'))
from dczcodec import stream_decode
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(PORT)
class svr:   # assets/tools/svr.py header() (that module needs numpy)
    @staticmethod
    def header(b):
        assert b[:4] == b'GBIX'
        o = 8 + struct.unpack_from('<I', b, 4)[0]
        assert b[o:o + 4] == b'PVRT', 'no PVRT'
        return b[o + 8], b[o + 9], 0, 0, o + 16, struct.unpack_from('<I', b, o + 4)[0]
def nep_chunks(b):   # assets/tools/pvrtex/pvrtex.py nep_chunks (func_000DD850 layout)
    out, p = [], 0
    while p + 16 <= len(b):
        t, hs, ds, ts = struct.unpack_from('<4I', b, p)
        if t == 3: out.append((p, t, hs, ds, ts)); return out
        if t > 3 or hs < 16 or ts < hs + ds or ts % 32 or p + ts > len(b): return None
        out.append((p, t, hs, ds, ts)); p += ts
    return None
ARGS = [a for a in sys.argv[1:] if not a.startswith('--')]
DC = ARGS[0] if ARGS else os.path.join('assets', 'converted', 'disc', 'ONEPS2.AFS')
RAW = ARGS[1] if len(ARGS) > 1 else os.path.expanduser('~/Desktop/game/PS2ROOT/ONEPS2.AFS')
OUT = sys.argv[sys.argv.index('--out') + 1] if '--out' in sys.argv else os.path.join('build-abi', 'afs_layout.txt')

def decode(f, off, size):
    f.seek(off); d = f.read(size)
    lz = d[:4] in (b'DCZ3', b'DCZ4')
    if d[:4] in (b'DCZ1', b'DCZ3'): return stream_decode(lz, d[16:16 + struct.unpack_from('<I', d, 8)[0]], struct.unpack_from('<I', d, 4)[0])
    if d[:4] in (b'DCZ2', b'DCZ4'):
        raw, ns, hb = struct.unpack_from('<III', d, 4); o = bytearray(raw)
        for k in range(ns):
            oo, rl, src, zl = struct.unpack_from('<IIII', d, 16 + 16 * k); f.seek(src)
            o[oo:oo + rl] = stream_decode(lz, f.read(zl), rl) if zl else bytes(rl)
        return bytes(o)
    return d
def table(p):
    f = open(p, 'rb'); f.seek(4); c = struct.unpack('<I', f.read(4))[0]; return f, [struct.unpack('<II', f.read(8)) for _ in range(c)]
def u32(b, o): return struct.unpack_from('<I', b + b'\0' * 8, o)[0]
def ents(b, base):
    n = u32(b, base + 4); out = []
    for k in range(min(n, 4096)):
        e = base + 8 + 64 * k
        if e + 64 > len(b): break
        out.append((b[e:e + 56].split(b'\0')[0], u32(b, e + 56), u32(b, e + 60)))
    return n, out

F = []; CNT = collections.Counter()
def find(kind, where, detail=''): F.append(f'{kind}\t{where}\t{detail}'); CNT[kind] += 1

def leaf(name, r, d, where):
    if r == d: CNT['leaf identical'] += 1; return
    ext = os.path.splitext(name.lower())[1]
    if ext == '.svr':
        try:
            hr, hd = svr.header(r), svr.header(d); o = hr[4]
            if r[:o] == d[:o]: CNT['svr header kept'] += 1
            else: find('svr header changed (substituted leaf?)', where, f'payload offset {o:#x} / {hd[4]:#x}')
        except Exception as e: find('svr unparsed', where, repr(e)[:80])
    elif ext == '.nep':
        cr, cd = nep_chunks(r), nep_chunks(d)
        if cr is None or cd is None:
            find('nep not a chunk list', where, f'raw {cr is not None} dc {cd is not None}'); return
        if len(cr) != len(cd): find('nep chunk count', where, f'{len(cr)} -> {len(cd)}'); return
        bad = []
        for k, ((pr, tr, hr_, dr, tsr), (pd, td, hd_, dd, tsd)) in enumerate(zip(cr, cd)):
            if tr != td or hr_ != hd_: bad.append(f'chunk {k} type/hdr {tr}/{hr_} -> {td}/{hd_}')
            elif k < len(cr) - 1 and tr != 0 and r[pr:pr + tsr] != d[pd:pd + tsd]: bad.append(f'chunk {k} type {tr} bytes differ')
            elif tsd % 32 and k < len(cr) - 1: bad.append(f'chunk {k} total {tsd:#x} not 32-aligned')
            elif tr == 0 and (r[pr:pr + 8] + r[pr + 16:pr + hr_] != d[pd:pd + 8] + d[pd + 16:pd + hd_]):
                bad.append(f'chunk {k} texture header (outside the size fields) differs')
            elif tr == 0:
                try:
                    o = svr.header(r[pr + hr_:pr + hr_ + dr])[4]
                    if r[pr + hr_:pr + hr_ + o] != d[pd + hd_:pd + hd_ + o]: bad.append(f'chunk {k} GBIX/PVRT header differs')
                except Exception: pass
        if r[cr[-1][0]:] != d[cd[-1][0]:]: bad.append('end chunk differs')
        if bad: find('nep walk', where, '; '.join(bad[:3]))
        else: CNT['nep walk kept'] += 1
    elif ext == '.dat':
        if len(r) != len(d): find('dat size', where, f'{len(r):#x} -> {len(d):#x}'); return
        k = next(i for i in range(len(r)) if r[i] != d[i])
        CNT['dat same size'] += 1; DATFIRST.append(k)
    else: find(f'{ext or "(none)"} leaf changed', where, f'{len(r):#x} -> {len(d):#x}')
DATFIRST = []

def walk(r, rb, d, db, where, depth=0):
    nr, er = ents(r, rb); nd, ed = ents(d, db)
    if nr != nd or [e[0] for e in er] != [e[0] for e in ed]:
        find('one. entries differ', where, f'{nr} -> {nd}'); return
    CNT['containers'] += 1
    for (nm, ro, rs), (_, do, ds) in zip(er, ed):
        w = f'{where}/{nm.decode("ascii", "replace")}'
        if db + do + ds > len(d): find('entry past container end', w, f'off {do:#x} size {ds:#x} len {len(d) - db:#x}')
        if do % 32: find('entry offset not 32-aligned', w, f'{do:#x}')
        isone = b'.one' in nm or b'.ONE' in nm
        if rs == 0:
            CNT['size-0 entries'] += 1
            if isone and u32(d, db + do + 4) != u32(r, rb + ro + 4):
                find('size-0 .one child header differs', w, f'count {u32(r, rb + ro + 4):#x} -> {u32(d, db + do + 4):#x}')
            if ds: find('size-0 entry got data', w, f'{ds:#x}')
            continue
        rsub, dsub = r[rb + ro:rb + ro + rs], d[db + do:db + do + ds]
        if isone and rsub[:4] == b'one.' and depth < 8:
            if dsub[:4] != b'one.': find('child container lost its header', w); continue
            walk(r, rb + ro, d, db + do, w, depth + 1); continue
        leaf(nm.decode('ascii', 'replace'), rsub, dsub, w)

def main():
    alias = {}
    for row in csv.DictReader(open(os.path.join('assets', 'afs_langremap.csv'))):
        if row['lang_code'] == '1': alias[int(row['from_index'])] = int(row['to_index'])
    others = {int(row['to_index']) for row in csv.DictReader(open(os.path.join('assets', 'afs_langremap.csv'))) if row['lang_code'] != '1'}
    fd, td = table(DC); fr, tr = table(RAW)
    if len(td) != len(tr): find('AFS entry count', 'top', f'{len(tr)} -> {len(td)}')
    for i in range(min(len(td), len(tr))):
        if i in others: CNT['language alias ids (not compared)'] += 1; continue
        src = alias.get(i, i)
        if not tr[src][1]:
            if td[i][1]: find('empty raw id has data', f'#{i}')
            continue
        r = decode(fr, *tr[src])
        try: d = decode(fd, *td[i])
        except Exception as e: find('DC entry undecodable', f'#{i}', repr(e)[:80]); continue
        CNT['ids compared'] += 1
        if r[:4] == b'one.' and d[:4] == b'one.': walk(r, 0, d, 0, f'#{i}')
        elif r[:4] == b'one.' or d[:4] == b'one.': find('top-level container kind differs', f'#{i}')
        else: leaf(f'#{i}', r, d, f'#{i}')
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    open(OUT, 'w').write(''.join(l + '\n' for l in F))
    if DATFIRST: CNT[f'dat first differing byte >= {min(DATFIRST):#x}'] = len(DATFIRST)
    kinds = sorted(k for k in CNT if k in {x.split('\t')[0] for x in F})
    print('afs_layout: ' + ', '.join(f'{k} {v}' for k, v in sorted(CNT.items()) if k not in kinds))
    print('afs_layout findings: ' + (', '.join(f'{k} {CNT[k]}' for k in kinds) or 'none') + f' -> {OUT}')

if __name__ == '__main__': main()
