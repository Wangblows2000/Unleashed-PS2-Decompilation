#!/usr/bin/env python3
"""Flycast cycle model (core/hw/sh4/sh4_cycles.cpp, MMU on) over a path through a function.
usage: fcost.py elf func start_off [-t off,off..] [-n maxsteps] [-v]
 walks from func+start_off; conditional branches not taken unless their offset is in -t; a call through a register
 (the callee not counted) goes on behind it; stops on return to start or rts."""
import os,sys,re,subprocess
OD=os.environ.get('SH_OBJDUMP','/opt/toolchains/dc/sh-elf/bin/sh-elf-objdump')
TAB=[]
for l in open(os.environ.get('FLYCAST_SRC',os.path.expanduser('~/src/flycast'))+'/core/hw/sh4/sh4_opcode_list.cpp'):
    m=re.match(r'\s*\{[^,]*,\s*i([01nmi_dx]+)\s*,[^,]*,[^,]*,\s*(\w+)\s*,\s*"([^"]*)"\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(\w+)\s*,\s*(\d+)',l)
    if m:
        p=m.group(1).replace('_','')
        if len(p)!=16: continue
        mask=int(''.join('1' if c in '01' else '0' for c in p),2); key=int(''.join(c if c in '01' else '0' for c in p),2)
        TAB.append((bin(mask).count('1'),mask,key,m.group(3),int(m.group(4)),m.group(6),int(m.group(7)),m.group(2)))
TAB.sort(reverse=True)
MEM={2,3,5,6,7,12,17,18,19,22,23,25,27,29,31,33,35}
def desc(op):
    for _,mask,key,name,iss,unit,ex,typ in TAB:
        if op&mask==key: return name,iss,unit,ex in MEM,typ
    raise SystemExit('unknown op %04x'%op)
def main():
    global LIN
    a=sys.argv[1:]; LIN='-l' in a; a=[x for x in a if x!='-l']; v='-v' in a; a=[x for x in a if x!='-v']
    taken=set(); maxn=100000
    if '-t' in a: i=a.index('-t'); taken={int(x,0) for x in a[i+1].split(',') if x}; del a[i:i+2]
    if '-n' in a: i=a.index('-n'); maxn=int(a[i+1]); del a[i:i+2]
    elf,func,start=a[0],a[1],int(a[2],0)
    d=subprocess.run([OD,'-d','--disassemble='+func,elf],capture_output=True,text=True).stdout
    ins={};base=None
    for l in d.split('\n'):
        m=re.match(r'\s*([0-9a-f]+):\s+([0-9a-f]{2}) ([0-9a-f]{2})\s+(.*)',l)
        if m:
            ad=int(m.group(1),16)
            if base is None: base=ad
            ins[ad]=(int(m.group(3)+m.group(2),16),m.group(4).strip())
    pc=base+start; tot=0; n=0; mem=0; nblk=0
    last='CO'; memops=0; blk=0; blkstart=pc; out=[]
    def endblk():
        nonlocal last,memops,blk,nblk
        out.append('  block %+5x: %d cycles (%d memops)'%(blkstart-base,blk,memops)); last='CO'; memops=0; blk=0; nblk+=1
    def step(pc):
        nonlocal tot,n,mem,last,memops,blk
        op,txt=ins[pc]; name,iss,unit,ismem,typ=desc(op); c=0
        if ismem:
            memops+=1; mem+=1
            if memops<4: c=5
        if last=='CO' or unit=='CO' or (last==unit and last!='MT'): last=unit; c+=iss
        else: last='CO'
        tot+=c; blk+=c; n+=1
        if v: print('%+5x %-28s %-2s %d%s'%(pc-base,txt.replace('\t',' '),unit,c,' M' if ismem else ''))
        return op,txt,typ
    for _ in range(maxn):
        op,txt,typ=step(pc)
        if typ.startswith('Branch') or txt.startswith('rts'):
            m=re.search(r'\s([0-9a-f]+) <',txt)
            tgt=int(m.group(1),16) if m else None
            delayed = typ.endswith('_d') or txt.startswith(('bra','rts','bsr','jmp','jsr'))
            cond = txt.split()[0] in ('bt','bf','bt.s','bf.s','bt/s','bf/s')
            tk = (not cond) or ((pc-base) in taken)
            if delayed: step(pc+2)
            endblk()
            if txt.startswith('rts') and not LIN: break
            if LIN and pc+(4 if delayed else 2) not in ins: break
            if tgt is None and txt.startswith('braf'):   # braf rN after mov.w <pool>,rN (gcc's far branch): its target
                rn = txt.split()[1]
                for b in range(pc - 2, pc - 12, -2):
                    if b in ins and re.match(r'mov\.w\s.*,%s\s*!\s*([0-9a-f]+)' % rn, ins[b][1]):
                        d = int(re.search(r'!\s*([0-9a-f]+)', ins[b][1]).group(1), 16); tgt = pc + 4 + (d - 0x10000 if d & 0x8000 else d); break
            if tgt is None and not txt.startswith('rts'): tk = False          # jsr / bsrf / jmp @r: the call returns, the walk goes on behind it
            pc = (tgt if tk else pc+(4 if delayed else 2)) if not LIN else pc+(4 if delayed else 2)
            blkstart=pc
            if pc==base+start: break
        else:
            pc+=2
            if pc not in ins: endblk(); break
    print('\n'.join(out)); print('%s+%x: %d cycles, %d instrs, %d mem ops, %d blocks'%(func,start,tot,n,mem,nblk))
main()
