#!/usr/bin/env python3
"""Regression test for tools/make_gdi.py incremental mode: every incremental update must give exactly the bytes
a from-scratch build of the same inputs gives (both layouts), and validate_gdi.py --full must pass.

usage: test_make_gdi.py ELF_A ELF_B WORKDIR      (two different small sh-elf ELFs; WORKDIR is wiped per case)
Cases: boot file change (grow/shrink), data file rewritten with same size (new inode), data file grown,
file added + removed (directory size change), ONEPS2.AFS shrunk, revert to the first inputs.
Donor pool (--pool): a retired image of other inputs / the other layout / --exclude gives the from-scratch bytes; a
donor modified after its state, one held open by a process and one without overlap are not used; a hard-linked
snapshot keeps its bytes when the image is updated; a version-1 state is accepted once.
"""
import hashlib, os, random, shutil, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.join(HERE, '..', '..', 'tools')

def sha(p):
    h = hashlib.sha1()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(8 << 20), b''): h.update(b)
    return h.hexdigest()

def put(p, n, seed):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    r = random.Random(seed)
    with open(p + '.tmp', 'wb') as f: f.write(r.randbytes(n))
    os.replace(p + '.tmp', p)

LOG = []
def gdi(elf, data, out, layout, *extra, pool=None):
    LOG.append(subprocess.run([sys.executable, os.path.join(TOOLS, 'make_gdi.py'), elf, data, out, '--layout', layout, *extra,
                               '--pool', pool or os.path.join(out, 'nopool')], check=True, capture_output=True, text=True).stdout)
    vx = [x for x in extra if x != '--full']
    subprocess.run([sys.executable, os.path.join(TOOLS, 'validate_gdi.py'), out, data, '--full', *vx], check=True,
                   stdout=subprocess.DEVNULL)
    return sha(os.path.join(out, 'track03.bin'))

def pool_cases(elf_a, elf_b, work):
    """donor pool + track identity checks (tools/make_gdi.py take_donor / trusted_state)"""
    import json
    fails = 0
    shutil.rmtree(work, ignore_errors=True)
    data = os.path.join(work, 'data'); pool = os.path.join(work, 'pool'); os.makedirs(pool)
    for i in range(12): put(os.path.join(data, 'ADX', 'F%02d.ADX' % i), 30000 + 977 * i, i)
    put(os.path.join(data, 'ONEPS2.AFS'), 3 << 20, 99); put(os.path.join(data, 'PS2_MOV/M1.M1V'), 50000, 97)
    n = [0]
    def image(elf, layout, *extra):   # an image built from scratch in its own directory
        n[0] += 1; d = os.path.join(work, 'img%d' % n[0]); gdi(elf, data, d, layout, *extra); return d
    def clear(): [shutil.rmtree(os.path.join(pool, x)) for x in os.listdir(pool) if not x.startswith('.')]
    def retire(d): os.replace(d, os.path.join(pool, '%04d_%s' % (n[0], os.path.basename(d)))); n[0] += 1
    def ref(elf, layout, *extra):
        d = os.path.join(work, 'ref'); shutil.rmtree(d, ignore_errors=True); return gdi(elf, data, d, layout, *extra, '--full')
    def case(name, ok):
        nonlocal fails; fails += not ok; print(f'pool     {name:44s} {"OK" if ok else "FAIL"}')
    out = os.path.join(work, 'out')
    def build(elf, layout, *extra):
        shutil.rmtree(out, ignore_errors=True); h = gdi(elf, data, out, layout, *extra, pool=pool); return h, 'make_gdi: donor' in LOG[-1]
    # boot change, layout switch, --exclude, a grown file: each from a retired image
    for name, (e0, l0, x0), (e1, l1, x1), want in (
            ('boot B from a boot A donor', (elf_a, 'compact', ()), (elf_b, 'compact', ()), True),
            ('compact after an end-layout image (every extent differs)', (elf_a, 'end', ()), (elf_a, 'compact', ()), False),
            ('--exclude PS2_MOV from a full donor', (elf_a, 'compact', ()), (elf_b, 'compact', ('--exclude', 'PS2_MOV')), None)):
        retire(image(e0, l0, *x0)); h, used = build(e1, l1, *x1)
        case(name + (' (donor used)' if used else ' (full write)'), h == ref(e1, l1, *x1) and (want is None or used == want))
        clear()
    d = image(elf_a, 'compact'); retire(d); put(os.path.join(data, 'ADX', 'F03.ADX'), 30000 + 977 * 3, 1234)
    h, used = build(elf_a, 'compact'); case('rewritten data file from an older donor', used and h == ref(elf_a, 'compact'))
    clear(); retire(image(elf_a, 'compact')); put(os.path.join(data, 'ADX', 'F03.ADX'), 70001, 1234)
    h, used = build(elf_a, 'compact'); case('grown file shifts most extents: full write', not used and h == ref(elf_a, 'compact'))
    # a donor modified after its state was written is rejected
    d = image(elf_a, 'compact'); os.utime(os.path.join(d, 'track03.bin')); retire(d)
    h, used = build(elf_b, 'compact'); case('modified donor rejected', not used and h == ref(elf_b, 'compact'))
    clear()
    # a donor some process holds open is skipped
    d = image(elf_a, 'compact'); retire(d)
    held = open(os.path.join(pool, sorted(x for x in os.listdir(pool) if not x.startswith('.'))[-1], 'track03.bin'), 'rb')
    h, used = build(elf_b, 'compact'); held.close(); case('donor held open skipped', not used and h == ref(elf_b, 'compact'))
    clear()
    # a donor without overlap (other data) is not used
    other = os.path.join(work, 'other')
    for i in range(12): put(os.path.join(other, 'ADX', 'F%02d.ADX' % i), 30000 + 977 * i, 500 + i)
    put(os.path.join(other, 'ONEPS2.AFS'), 3 << 20, 599)
    d = os.path.join(work, 'img_other'); gdi(elf_a, other, d, 'compact'); retire(d)
    h, used = build(elf_a, 'compact'); case('zero-overlap donor not used', not used and h == ref(elf_a, 'compact'))
    clear()
    # a hard-linked snapshot of the image keeps its bytes when the image is updated in place
    shutil.rmtree(out, ignore_errors=True); h0 = gdi(elf_a, data, out, 'compact', pool=pool)
    snap = os.path.join(work, 'snap'); os.makedirs(snap); os.link(os.path.join(out, 'track03.bin'), os.path.join(snap, 'track03.bin'))
    h1 = gdi(elf_b, data, out, 'compact', pool=pool)
    case('hard-linked snapshot unchanged by an update', sha(os.path.join(snap, 'track03.bin')) == h0 and h1 == ref(elf_b, 'compact'))
    # a version-1 state (no track identity) is accepted once, then rewritten as version 2
    sp = os.path.join(out, '.make_gdi_state.json.track03.bin'); st = json.load(open(sp)); st['v'] = 1; del st['track']
    os.unlink(os.path.join(snap, 'track03.bin')); json.dump(st, open(sp, 'w'))
    h2 = gdi(elf_a, data, out, 'compact', pool=pool)
    case('version-1 state accepted once', 'incremental' in LOG[-1] and json.load(open(sp))['v'] == 2 and h2 == ref(elf_a, 'compact'))
    shutil.rmtree(work, ignore_errors=True)
    return fails

def main(elf_a, elf_b, work):
    fails = 0
    for layout in ('compact', 'end'):
        shutil.rmtree(work, ignore_errors=True)
        data = os.path.join(work, 'data'); inc = os.path.join(work, 'inc'); ref = os.path.join(work, 'ref')
        for i in range(40):   # nested dirs, odd sizes, empty and sector-multiple files, many records per directory
            d = ['ADX', 'ADX/VOICE/ENG/C_TALK/05', 'ADX/SYS', 'MISC'][i % 4]
            put(os.path.join(data, d, 'F%02d_LONGNAME.ADX' % i), [0, 2048, 4096 * 3, 12345, 70001][i % 5] + i, i)
        put(os.path.join(data, 'ONEPS2.AFS'), 3 << 20, 99); put(os.path.join(data, 'PSDATA.BIN'), 200000, 98)
        put(os.path.join(data, 'PS2_MOV/M1.M1V'), 50000, 97)
        steps = [
            ('fresh A', lambda: None, elf_a),
            ('boot B (grow)', lambda: None, elf_b),
            ('boot A (shrink)', lambda: None, elf_a),
            ('same-size rewrite', lambda: put(os.path.join(data, 'ADX/SYS/F02_LONGNAME.ADX'), 4096 * 3 + 2, 1234), elf_a),
            ('grow middle file', lambda: put(os.path.join(data, 'ADX/F00_LONGNAME.ADX'), 300000, 5), elf_a),
            ('add+remove files', lambda: (put(os.path.join(data, 'MISC/NEW.BIN'), 5000, 7),
                                          os.unlink(os.path.join(data, 'MISC/F03_LONGNAME.ADX')),
                                          [put(os.path.join(data, 'MISC/X%03d.DAT' % k), 10, k) for k in range(60)]), elf_b),
            ('shrink AFS', lambda: put(os.path.join(data, 'ONEPS2.AFS'), 1 << 20, 99), elf_b),
            ('exclude PS2_MOV', lambda: None, elf_b),
        ]
        first = None
        for name, mutate, elf in steps:
            mutate()
            extra = ['--exclude', 'PS2_MOV'] if name == 'exclude PS2_MOV' else []
            h_inc = gdi(elf, data, inc, layout, *extra)
            shutil.rmtree(ref, ignore_errors=True)
            h_ref = gdi(elf, data, ref, layout, *extra)
            ok = h_inc == h_ref
            fails += not ok
            print(f'{layout:8s} {name:20s} {"OK" if ok else "MISMATCH"} {h_inc[:12]} {h_ref[:12]}')
            if first is None: first = h_ref
        h_det = gdi(elf_a, data, os.path.join(work, 'det1'), layout); h_det2 = gdi(elf_a, data, os.path.join(work, 'det2'), layout)
        print(f'{layout:8s} {"deterministic":20s} {"OK" if h_det == h_det2 else "MISMATCH"}'); fails += h_det != h_det2
    fails += pool_cases(elf_a, elf_b, work)
    shutil.rmtree(work, ignore_errors=True)
    print('test_make_gdi:', 'PASS' if not fails else f'FAIL ({fails})')
    sys.exit(1 if fails else 0)

if __name__ == '__main__':
    main(*sys.argv[1:4])
