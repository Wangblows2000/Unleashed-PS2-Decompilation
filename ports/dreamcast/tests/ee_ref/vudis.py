import os
# own VU micro disassembler (VU manual): the one VU0 program of the ELF
import struct,sys,collections
b=open(os.environ['EE_ELF'],'rb').read(); w=lambda a:struct.unpack_from('<I',b,0x200+a-0xD0000)[0]
import dec
def prog():
    L=[]
    for base,n in((0x7534E8,256),(0x753CF0,45)):
        for i in range(n): L.append((w(base+8*i),w(base+8*i+4)))
    return L
def upper(u):
    x=dec.dec((0x25<<25)|(u&0x1FFFFFF))
    return x and (x[0]+('.'+x[1] if x[1] else '')+' '+','.join(map(str,x[2])))
def s(v,n): return v-(1<<n) if v>>(n-1)&1 else v
def lower(l):
    op=l>>25; d=''.join(c for c,k in zip('xyzw',(24,23,22,21)) if l>>k&1); it=l>>16&31; is_=l>>11&31; id_=l>>6&31; im=s(l&0x7FF,11)
    N={0:'lq',1:'sq',4:'ilw',5:'isw',8:'iaddiu',9:'isubiu',0x10:'fceq',0x11:'fcset',0x12:'fcand',0x13:'fcor',0x14:'fseq',0x15:'fsset',0x16:'fsand',0x17:'fsor',0x18:'fmeq',0x1a:'fmand',0x1b:'fmor',0x1c:'fcget',0x20:'b',0x21:'bal',0x24:'jr',0x25:'jalr',0x28:'ibeq',0x29:'ibne',0x2c:'ibltz',0x2d:'ibgtz',0x2e:'iblez',0x2f:'ibgez'}
    if op==0x40:
        f=l&63
        if f<60: return {48:'iadd',49:'isub',50:'iaddi',52:'iand',53:'ior'}.get(f,'?%d'%f)+' vi%d,vi%d,%s'%((id_ if f!=50 else it),is_,('vi%d'%it if f!=50 else s(id_,5)))
        k=(l>>6&31)<<2|(f&3)
        n={48:'move',49:'mr32',52:'lqi',53:'sqi',54:'lqd',55:'sqd',56:'div',57:'sqrt',58:'rsqrt',59:'waitq',60:'mtir',61:'mfir',62:'ilwr',63:'iswr',64:'rnext',65:'rget',66:'rinit',67:'rxor',104:'xtop',105:'xitop',108:'xgkick'}.get(k,'?s%d'%k)
        if n in('div','sqrt','rsqrt'): return n+' Q,vf%d%s,vf%d%s'%(is_,'xyzw'[l>>21&3],it,'xyzw'[l>>23&3])
        return n+('.'+d if d else '')+' t%d,s%d'%(it,is_)
    n=N.get(op,'?op%x'%op)
    if n in('iaddiu','isubiu'): return n+' vi%d,vi%d,%d'%(it,is_,(l&0x7FF)|(l>>21&15)<<11)
    if n[:2] in('fc',): return n+' %x'%(l&0xFFFFFF)
    return n+('.'+d if d else '')+' t%d,s%d,%d'%(it,is_,im)
if __name__=='__main__':
    P=prog(); c=collections.Counter()
    for i,(l,u) in enumerate(P):
        lo=('loi %g'%struct.unpack('<f',struct.pack('<I',l))[0]) if u>>31 else lower(l)
        fl=''.join(c_ for c_,k in zip('IEMDT',(31,30,29,28,27)) if u>>k&1)
        c[lo.split()[0].split('.')[0]]+=1
        if len(sys.argv)>1: print(i,fl,upper(u),'|',lo)
    print(dict(c))
