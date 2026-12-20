#!/usr/bin/env python3
"""Every record array gamelink walks (walked_tables: a formed base stepped by a constant) under the old and the
current strided_run: which function pointers the NULL-hole / overlay-stop rule adds (docs/COMPLETENESS.md section 9).
usage (from a ports/dreamcast tree whose tools/gamelink.py is the one to test, ~/src/venv python):
  strided_tables.py MAIN_PORT_DIR [SLUS_ELF]   # SLUS default MAIN_PORT_DIR/../../orig/SLUS_218.46; MAIN_PORT_DIR: a tree with build/game/{funcaddrs.txt, fnptr.c} and build/psdata.bin"""
import sys,os,struct,re,collections,time
sys.path.insert(0,'tools')
import gamelink as gl
M=sys.argv[1] if len(sys.argv) > 1 else '.'
elf=open(sys.argv[2] if len(sys.argv) > 2 else os.path.join(M, '..', '..', 'orig', 'SLUS_218.46'),'rb').read()
img=open(M+'/build/psdata.bin','rb').read()
inv=sorted(int(l,16) for l in open(M+'/build/game/funcaddrs.txt') if l.strip()); invs=set(inv)
fp=open(M+'/build/game/fnptr.c').read(); k=fp.index('game_funcs[]')
linked={int(a,16) for a in re.findall(r'\{0x([0-9A-F]{8})u, ',fp[k:])}
def old(img, c, s, starts):
    def W(x): return struct.unpack_from('<I', img, x - 0x00600000)[0] if 0x00600000 <= x <= 0x00600000 + len(img) - 4 else None
    out = []
    if not 0x00600000 <= c < 0x00600000 + len(img) or c & 3: return out
    for k in range(0, s, 4):
        if W(c + k) not in starts or W(c + k + s) not in starts or W(c + k + 2 * s) not in starts: continue
        i = 0
        while W(c + k + s * i) in starts: out.append(W(c + k + s * i)); i += 1
    return out
cache={}; tabs=collections.defaultdict(set); t=time.time()
for a in inv:
    if not (0xD0000<=a<0x6FF1E0) or a not in linked: continue
    for c,s in gl.walked_tables(elf, inv, a, cache): tabs[(c,s)].add(a)
print('walked tables (formed base + pointer step) in linked functions: %d, %.0f s'%(len(tabs),time.time()-t))
tot=0
for (c,s),fs in sorted(tabs.items()):
    o=old(img,c,s,invs); n=gl.strided_run(img,c,s,invs)
    assert n[:len(o)]==o
    add=sorted(set(n)-set(o))
    if o or add:
        un=[x for x in add if x not in linked]
        print('table %08X stride 0x%X walked by %s: old %d, new %d, added %d (not linked in the 12-14 build: %d)%s'%(c,s,' '.join('func_%08X'%f for f in sorted(fs)[:3]),len(o),len(n),len(add),len(un),(' '+' '.join('%08X'%x for x in un[:8])) if un and len(un)<=8 else ''))
        tot+=len(un)
print('total newly wanted functions that were not linked:',tot)
