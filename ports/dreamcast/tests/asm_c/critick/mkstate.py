# mkstate.py RUN_DIR NM_FILE OUT_DIR: the *.ram memory images of a run (tools/input 'dump' steps) as state files for `states`:
# every backed PS2 page, words that point to linked game functions turned back into their PS2 addresses.
# NM_FILE: sh-elf-nm of the ELF that ran.
import glob, os, re, struct, sys
run, nm, out = sys.argv[1:4]; here = os.path.dirname(os.path.abspath(__file__)); alias, fn, apt = {}, {}, None
for l in open(here + '/../../../src/game/sdk_map.txt'):
    x = re.match(r'0x([0-9A-Fa-f]{8})\s+(\w+)', l)
    if x: alias.setdefault(x[2], int(x[1], 16))
for l in open(nm):
    p = l.split()
    if len(p) < 3 or p[1] not in 'tTwW': continue
    n = p[2].lstrip('_'); x = re.match(r'(?:wrap_)?func_([0-9A-F]{8})$', n); a = int(x[1], 16) if x else alias.get(n)
    if a: fn[int(p[0], 16)] = a
for l in open(run + '/serial.txt', errors='replace'):
    x = re.match(r'vmem: anon table va 00700000 size (\w+) shift 16 apt (\w+)', l)
    if x: apt = int(x[1], 16), int(x[2], 16) & 0x1fffffff
os.makedirs(out, exist_ok=True)
for f in sorted(glob.glob(run + '/*.ram')):
    r = open(f, 'rb').read(); n = 0
    with open(out + '/' + os.path.basename(f)[:-4] + '.st', 'wb') as o:
        for i in range(apt[0] >> 16):
            e = struct.unpack_from('<I', r, apt[1] - 0x0C000000 + 4 * i)[0]
            if not e: continue
            w = [fn.get(v, v) for v in struct.unpack_from('<16384I', r, (e & 0x1fffffff) - 0x0C000000)]
            o.write(struct.pack('<I16384I', 0x700000 + (i << 16), *w)); n += 1
    print(os.path.basename(f), n, 'pages')
