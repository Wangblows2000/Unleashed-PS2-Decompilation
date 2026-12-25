import re,struct,sys,os
W=os.environ['EE_TREE']
b=open(os.environ['EE_ELF'],'rb').read(); w=lambda a:struct.unpack_from('<I',b,0x200+a-0xD0000)[0]
L=[('0054D210',3,0,0,424),('0059B4A0',3,1,0,1096),('00630DD0',6,0,1,524),('0059AC20',3,0,0,740),('006220A0',4,0,1,964),('001FA620',3,0,1,0),('001FA590',3,0,1,0),('00523180',3,0,0,0),('0058E2B0',3,1,0,0),('001F9590',3,0,1,0),('00517F30',2,0,1,0),('001F9670',2,1,1,0),('001F9600',3,0,1,0)]
def end(a):   # to the last jr ra before a function that starts after it
    x=a; far=a
    while 1:
        v=w(x); o=v>>26
        if o in(4,5,6,7,20,21,22,23) or (o==1 and (v>>16&31)<4) or (o==17 and v>>21&31==8): far=max(far,x+4+4*((v&0xFFFF^0x8000)-0x8000))
        if v==0x03E00008 and x+8>far: return x+8
        x+=4
run=set(); todo=[int(l[0],16) for l in L]
while todo:
    a=todo.pop()
    if a in run or a==0x62F5E0 or a==0x622470: continue
    run.add(a)
    for x in range(a,end(a),4):
        if w(x)>>26==3: todo.append((w(x)&0x3FFFFFF)<<2)
t=['struct fn{u32 a;int n,fn;const char*name;void*f;int test;u32 size;int ret;};']+['extern void func_%s();'%l[0] for l in L]
t.append('static const struct fn FN[]={'+','.join('{0x%s,%d,%d,"%s",(void*)func_%s,1,%d,%d}'%(n,i,f,n,n,end(int(n,16))-int(n,16),r) for n,i,f,r,_ in L)+'};')
t.append('static const u32 RUN[]={'+','.join('0x%X'%a for a in sorted(run))+'};\n#define NFN %d\n#define NRUN %d'%(len(L),len(run))); open('tabf.h','w').write('\n'.join(t)); print(' '.join('%X'%a for a in sorted(run)))
