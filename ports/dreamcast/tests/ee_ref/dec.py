import struct
L='xyzw'
S1={}
for b,n in ((0,'vadd'),(4,'vsub'),(8,'vmadd'),(12,'vmsub'),(16,'vmax'),(20,'vmini'),(24,'vmul')):
    for k in range(4): S1[b+k]=(n,L[k])
for f,n,s in ((28,'vmul','q'),(29,'vmax','i'),(30,'vmul','i'),(31,'vmini','i'),(32,'vadd','q'),(33,'vmadd','q'),(34,'vadd','i'),(35,'vmadd','i'),(36,'vsub','q'),(37,'vmsub','q'),(38,'vsub','i'),(39,'vmsub','i'),(40,'vadd',''),(41,'vmadd',''),(42,'vmul',''),(43,'vmax',''),(44,'vsub',''),(45,'vmsub',''),(46,'vopmsub',''),(47,'vmini','')): S1[f]=(n,s)
for f,n in ((48,'viadd'),(49,'visub'),(50,'viaddi'),(52,'viand'),(53,'vior'),(56,'vcallms'),(57,'vcallmsr')): S1[f]=(n,None)
S2={}
for b,n in ((0,'vadda'),(4,'vsuba'),(8,'vmadda'),(12,'vmsuba'),(24,'vmula')):
    for k in range(4): S2[b+k]=(n,L[k])
for f,n,s in ((28,'vmula','q'),(30,'vmula','i'),(32,'vadda','q'),(33,'vmadda','q'),(34,'vadda','i'),(35,'vmadda','i'),(36,'vsuba','q'),(37,'vmsuba','q'),(38,'vsuba','i'),(39,'vmsuba','i'),(40,'vadda',''),(41,'vmadda',''),(42,'vmula',''),(44,'vsuba',''),(45,'vmsuba',''),(46,'vopmula','')): S2[f]=(n,s)
for f,n in ((16,'vitof0'),(17,'vitof4'),(18,'vitof12'),(19,'vitof15'),(20,'vftoi0'),(21,'vftoi4'),(22,'vftoi12'),(23,'vftoi15'),(29,'vabs'),(31,'vclipw'),(47,'vnop'),(48,'vmove'),(49,'vmr32'),(52,'vlqi'),(53,'vsqi'),(54,'vlqd'),(55,'vsqd'),(56,'vdiv'),(57,'vsqrt'),(58,'vrsqrt'),(59,'vwaitq'),(60,'vmtir'),(61,'vmfir'),(62,'vilwr'),(63,'viswr'),(64,'vrnext'),(65,'vrget'),(66,'vrinit'),(67,'vrxor')): S2[f]=(n,None)
G='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
def dec(w):
    """COP2 word -> (name, dest, [operands]) in the form mips2c takes; None: not COP2"""
    op=w>>26; rs=w>>21&31; ft=w>>16&31; fs=w>>11&31; fd=w>>6&31; fu=w&63
    if op in(0x36,0x3E):
        o=w&0xFFFF; o-=(o&0x8000)*2
        return ('lqc2' if op==0x36 else 'sqc2','',['vf%d'%ft,(o,G[rs])])
    if op!=0x12: return None
    if not rs&16:
        n={1:'qmfc2',2:'cfc2',5:'qmtc2',6:'ctc2',8:'bc2'}.get(rs,'?%d'%rs)
        return (n+('.i' if w&1 else '.ni'),'',[G[ft],('vf%d' if rs in(1,5) else 'vi%d')%fs])
    dest=''.join(L[k] for k in range(4) if w>>(24-k)&1)
    F=lambda r,s='':'vf%d%s'%(r,s)
    if fu<60:
        e=S1.get(fu)
        if not e: return('?s1_%d'%fu,dest,[])
        n,s=e
        if s is None: return(n,'',[w>>6&0x7FFF]) if n=='vcallms' else (n,'',['vi%d'%fd,'vi%d'%fs,'vi%d'%ft])
        t={'q':'Q','i':'I'}.get(s) or F(ft,s)
        return(n+s,dest,[F(fd),F(fs),t])
    i=fd<<2|fu&3; e=S2.get(i)
    if not e: return('?s2_%d'%i,dest,[])
    n,s=e
    if s is not None:
        t={'q':'Q','i':'I'}.get(s) or F(ft,s)
        return(n+s,dest,['ACC',F(fs),t])
    fsf=L[w>>21&3]; ftf=L[w>>23&3]
    if n in('vdiv','vrsqrt'): return(n,'',['Q',F(fs,fsf),F(ft,ftf)])
    if n=='vsqrt': return(n,'',['Q',F(ft,ftf)])
    if n in('vnop','vwaitq'): return(n,'',[])
    if n=='vclipw': return(n,dest,[F(fs),F(ft,'w')])
    return(n,dest,[F(ft),F(fs)])
