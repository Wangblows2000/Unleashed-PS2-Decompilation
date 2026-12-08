#!/usr/bin/env python3
"""Memory census of a linked game ELF: bytes per section (.text/.rodata/.data/.bss) per origin.

usage: census.py ELF OBJS_LIST [--platform-objdir DIR ...] [--csv OUT.csv] [--funcs OUT.tsv]
Origin of a symbol = category of the object that defines it (path under build/game/obj/<category>/, platform objects,
VU generated code, gamelink stubs/fnptr); symbols defined by no listed object are KOS/newlib/libstdc++/libgcc
(classified by name where possible). Unnamed section contents (string literals, padding) are reported as residual.
--funcs writes every function symbol: address, size, origin, name (input for coverage/overlay tools)."""
import os, re, subprocess, sys, collections

NM = os.environ.get('NM', 'sh-elf-nm')
READELF = os.environ.get('READELF', 'sh-elf-readelf')

def category(path):
    p = path.replace('\\', '/')
    m = re.search(r'/build/game/obj/(.+)/[^/]+$', p)
    if m:
        c = m.group(1)
        if c.startswith('overlays'): return 'game:overlays'
        return 'game:' + c
    if '/build/game/' in p: return 'game:' + os.path.basename(p).split('.')[0]   # stubs.o, fnptr.o
    if '/obj/vu1/' in p or '/obj/vu0/' in p: return 'vu-generated'
    if '/platform/' in p or '/gobj/' in p or '/build/obj/' in p: return 'platform'
    return 'other-obj'

def nm_defined(files):
    out = collections.defaultdict(set)
    for i in range(0, len(files), 1500):
        r = subprocess.run([NM, '--defined-only', '-A'] + files[i:i + 1500], capture_output=True, text=True)
        for l in r.stdout.splitlines():
            f, _, rest = l.partition(':')
            parts = rest.split()
            if len(parts) == 3: out[parts[2]].add(f)
    return out

def sections(elf):
    r = subprocess.run([READELF, '-SW', elf], capture_output=True, text=True).stdout
    sec = []
    for l in r.splitlines():
        m = re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-f]+)\s+[0-9a-f]+\s+([0-9a-f]+)', l)
        if m and int(m.group(2), 16):
            sec.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    return sec

def libname(sym):
    s = sym.lstrip('_')
    if re.match(r'(Z[NSt]|ZT|ZN?St|cxa|gxx|cxx)', s) or 'cxxabi' in s: return 'libstdc++/abi'
    if re.match(r'(pvr|spu|snd|maple|cdrom|g2|dma|thd|sem|mutex|cond|genwait|irq|timer|fs_|vid|mmu|dcache|icache|sq_|arch|dbgio|kos|malloc_|net|vmu|rtc|syscall|asic|wdt|ubc|library|nmmgr|rwsem|recursive|sched|spinlock|tls|ptr|initcall|elf|fs|iso|romdisk)', s): return 'kos'
    return 'newlib/libgcc/kos'

def main():
    a = sys.argv[1:]
    elf, objs_list = a[0], a[1]
    csv = funcs_out = None; extra = []
    i = 2
    while i < len(a):
        if a[i] == '--csv': csv = a[i + 1]; i += 2
        elif a[i] == '--funcs': funcs_out = a[i + 1]; i += 2
        elif a[i] == '--platform-objdir': extra.append(a[i + 1]); i += 2
        else: sys.exit('bad arg ' + a[i])
    files = [f for f in open(objs_list).read().split() if f.endswith('.o')]
    for d in extra:
        for root, _, fs in os.walk(d):
            files += [os.path.join(root, f) for f in fs if f.endswith('.o')]
    defs = nm_defined(files)
    sec = sections(elf)
    def sec_of(addr):
        for n, s, z in sec:
            if s <= addr < s + z: return n
        return None
    r = subprocess.run([NM, '-S', '--defined-only', elf], capture_output=True, text=True).stdout
    tot = collections.defaultdict(int); cnt = collections.defaultdict(int); named = collections.defaultdict(int)
    fl = []
    seen = set()
    for l in r.splitlines():
        p = l.split()
        if len(p) != 4: continue
        addr, size, typ, name = int(p[0], 16), int(p[1], 16), p[2], p[3]
        if addr in seen or size == 0: continue      # aliases (several names, one address) counted once
        seen.add(addr)
        s = sec_of(addr)
        if s is None: continue
        if name in defs:
            cats = {category(f) for f in defs[name]}
            cat = sorted(cats)[0] if len(cats) == 1 else 'multi:' + '+'.join(sorted(cats))
        else:
            cat = 'lib:' + libname(name)
        tot[(cat, s)] += size; cnt[(cat, s)] += 1; named[s] += size
        if typ in 'Tt' and funcs_out is not None: fl.append((addr, size, cat, name))
    cats = sorted({c for c, _ in tot})
    snames = [n for n, _, _ in sec if n in ('.text', '.rodata', '.data', '.bss')]
    print('%-28s' % 'origin' + ''.join('%14s' % s for s in snames) + '%14s' % 'total')
    rows = []
    for c in sorted(cats, key=lambda c: -sum(tot[(c, s)] for s in snames)):
        t = sum(tot[(c, s)] for s in snames)
        print('%-28s' % c + ''.join('%14d' % tot[(c, s)] for s in snames) + '%14d' % t)
        rows.append((c, [tot[(c, s)] for s in snames], t))
    print('%-28s' % 'residual (unnamed)' + ''.join('%14d' % (z - named[n]) for n, _, z in sec if n in snames))
    print('%-28s' % 'section size' + ''.join('%14d' % z for n, _, z in sec if n in snames))
    if csv:
        with open(csv, 'w') as f:
            f.write('origin,' + ','.join(snames) + ',total\n')
            for c, v, t in rows: f.write('%s,%s,%d\n' % (c, ','.join(map(str, v)), t))
    if funcs_out:
        with open(funcs_out, 'w') as f:
            for addr, size, cat, name in sorted(fl): f.write('%08x\t%d\t%s\t%s\n' % (addr, size, cat, name))

if __name__ == '__main__':
    main()
