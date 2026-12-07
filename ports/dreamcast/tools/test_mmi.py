"""Host regression test: mips2c MMI lane ops + mtsab/qfsrv vs a Python reference (EE Core Instruction Set).
Usage: python3 tools/test_mmi.py OUT.cpp OUT.exp; g++ OUT.cpp; compare output with OUT.exp (make test_mmi)."""
import sys, random, subprocess, struct
sys.path.insert(0, 'tools'); import mips2c as M
random.seed(1)
def q(x): return [x & (2**64-1), x >> 64]
ops = [('paddh','t0','t1','t2'),('pminh','t0','t1','t2'),('pmaxh','t0','t1','t2'),('pcgth','t0','t1','t2'),('paddw','t0','t1','t2'),
       ('psrlh','t0','t1','15'),('psrah','t0','t1','3'),('psllh','t0','t1','4'),('psraw','t0','t1','16'),
       ('pextlb','t0','t1','t2'),('pextub','t0','t1','t2'),('ppacb','t0','t1','t2')]
def lanes(x,b): return [(x>>(i*b))&((1<<b)-1) for i in range(128//b)]
def pack(l,b): return sum((v&((1<<b)-1))<<(i*b) for i,v in enumerate(l))
def sx(v,b): return v-(1<<b) if v>>(b-1) else v
def ref(mn,a,c,imm):
    if mn in('paddh','pminh','pmaxh','pcgth'):
        A,B=lanes(a,16),lanes(c,16)
        f={'paddh':lambda x,y:x+y,'pminh':lambda x,y:min(sx(x,16),sx(y,16)),'pmaxh':lambda x,y:max(sx(x,16),sx(y,16)),'pcgth':lambda x,y:-1 if sx(x,16)>sx(y,16) else 0}[mn]
        return pack([f(x,y) for x,y in zip(A,B)],16)
    if mn=='paddw': return pack([x+y for x,y in zip(lanes(a,32),lanes(c,32))],32)
    if mn=='psrlh': return pack([x>>imm for x in lanes(a,16)],16)
    if mn=='psrah': return pack([sx(x,16)>>imm for x in lanes(a,16)],16)
    if mn=='psllh': return pack([x<<imm for x in lanes(a,16)],16)
    if mn=='psraw': return pack([sx(x,32)>>imm for x in lanes(a,32)],32)
    A,B=lanes(a,8),lanes(c,8)   # rs=a, rt=c
    if mn=='pextlb': return pack(sum([[B[i],A[i]] for i in range(8)],[]),8)
    if mn=='pextub': return pack(sum([[B[8+i],A[8+i]] for i in range(8)],[]),8)
    if mn=='ppacb': return pack([B[2*i] for i in range(8)]+[A[2*i] for i in range(8)],8)
prog=['#include <stdio.h>','#include <string.h>','#include <stdint.h>','typedef uint8_t u8; typedef int8_t s8; typedef uint16_t u16; typedef int16_t s16; typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef int64_t s64;','u32 dc_ee_sa;','int main(){ u64 r_t0,r_t1,r_t2,q_t0,q_t1,q_t2;']
exp=[]
for mn,d,s1,s2 in ops:
    a=random.getrandbits(128); c=random.getrandbits(128)
    o=[d,s1,s2] if not s2.isdigit() else [d,s1,s2]
    code=M.simple(mn,[x for x in o])
    prog.append(f'r_t1={q(a)[0]}ull;q_t1={q(a)[1]}ull;r_t2={q(c)[0]}ull;q_t2={q(c)[1]}ull; {code} printf("%016llx%016llx\\n",(unsigned long long)q_t0,(unsigned long long)r_t0);')
    imm=int(s2) if s2.isdigit() else 0
    exp.append('%032x'%(ref(mn,a,c,imm)&(2**128-1)))
# qfsrv: SA via mtsab
a=random.getrandbits(128); c=random.getrandbits(128)
prog.append(f'r_t1={q(a)[0]}ull;q_t1={q(a)[1]}ull;r_t2={q(c)[0]}ull;q_t2={q(c)[1]}ull; u64 r_t5=3; {M.simple("mtsab",["t5","0"])} {M.simple("qfsrv",["t0","t1","t2"])} printf("%016llx%016llx\\n",(unsigned long long)q_t0,(unsigned long long)r_t0);')
exp.append('%032x'%((((a<<128)|c)>>24)&(2**128-1)))
prog.append('return 0;}')
open(sys.argv[1],'w').write('\n'.join(prog))
open(sys.argv[2],'w').write('\n'.join(exp)+'\n')
