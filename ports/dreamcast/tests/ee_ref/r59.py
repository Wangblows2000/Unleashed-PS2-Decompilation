# own R5900 decoder from the EE core manual: word -> (mnemonic, [operands]); None = not an instruction I know
import sys,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import dec as D
G=D.G
SP={0:'sll',2:'srl',3:'sra',4:'sllv',6:'srlv',7:'srav',8:'jr',9:'jalr',10:'movz',11:'movn',12:'syscall',13:'break',15:'sync',16:'mfhi',17:'mthi',18:'mflo',19:'mtlo',20:'dsllv',22:'dsrlv',23:'dsrav',24:'mult',25:'multu',26:'div',27:'divu',32:'add',33:'addu',34:'sub',35:'subu',36:'and',37:'or',38:'xor',39:'nor',40:'mfsa',41:'mtsa',42:'slt',43:'sltu',44:'dadd',45:'daddu',46:'dsub',47:'dsubu',56:'dsll',58:'dsrl',59:'dsra',60:'dsll32',62:'dsrl32',63:'dsra32'}
RI={0:'bltz',1:'bgez',2:'bltzl',3:'bgezl',16:'bltzal',17:'bgezal',18:'bltzall',19:'bgezall',24:'mtsab',25:'mtsah'}
IM={8:'addi',9:'addiu',10:'slti',11:'sltiu',12:'andi',13:'ori',14:'xori',24:'daddi',25:'daddiu'}
LS={26:'ldl',27:'ldr',30:'lq',31:'sq',32:'lb',33:'lh',34:'lwl',35:'lw',36:'lbu',37:'lhu',38:'lwr',39:'lwu',40:'sb',41:'sh',42:'swl',43:'sw',44:'sdl',45:'sdr',46:'swr',55:'ld',63:'sd'}
M0={0:'paddw',1:'psubw',2:'pcgtw',3:'pmaxw',4:'paddh',5:'psubh',6:'pcgth',7:'pmaxh',8:'paddb',9:'psubb',10:'pcgtb',16:'paddsw',17:'psubsw',18:'pextlw',19:'ppacw',20:'paddsh',21:'psubsh',22:'pextlh',23:'ppach',24:'paddsb',25:'psubsb',26:'pextlb',27:'ppacb',30:'pext5',31:'ppac5'}
M1={1:'pabsw',2:'pceqw',3:'pminw',4:'padsbh',5:'pabsh',6:'pceqh',7:'pminh',10:'pceqb',16:'padduw',17:'psubuw',18:'pextuw',20:'padduh',21:'psubuh',22:'pextuh',24:'paddub',25:'psubub',26:'pextub',27:'qfsrv'}
M2={0:'pmaddw',2:'psllvw',3:'psrlvw',4:'pmsubw',8:'pmfhi',9:'pmflo',10:'pinth',12:'pmultw',13:'pdivw',14:'pcpyld',16:'pmaddh',17:'phmadh',18:'pand',19:'pxor',20:'pmsubh',21:'phmsbh',26:'pexeh',27:'prevh',28:'pmulth',29:'pdivbw',30:'pexew',31:'prot3w'}
M3={0:'pmadduw',3:'psravw',8:'pmthi',9:'pmtlo',10:'pinteh',12:'pmultuw',13:'pdivuw',14:'pcpyud',18:'por',19:'pnor',26:'pexch',27:'pcpyh',30:'pexcw'}
def sx(v): return v-65536 if v&32768 else v
def d(w,a):
    op=w>>26; rs=w>>21&31; rt=w>>16&31; rd=w>>11&31; sa=w>>6&31; fu=w&63; im=w&65535
    S,T,R=G[rs],G[rt],G[rd]; B='L%08X'%((a+4+4*sx(im))&0xFFFFFFFF)
    if op==0:
        n=SP.get(fu)
        if n is None: return None
        if n in('sll','srl','sra','dsll','dsrl','dsra','dsll32','dsrl32','dsra32'):
            if rs: return None
            return (n,[R,T,sa])
        if n in('sllv','srlv','srav','dsllv','dsrlv','dsrav'): return None if sa else (n,[R,T,S])
        if n=='jr': return (n,[S])
        if n=='jalr': return (n,[R,S])
        if n=='sync': return ('sync.p' if sa&16 else 'sync',[])
        if n in('syscall','break'): return (n,[w>>6&0xFFFFF])
        if n in('mfhi','mflo','mfsa'): return (n,[R])
        if n in('mthi','mtlo','mtsa'): return (n,[S])
        if n in('mult','multu'): return (n,[R,S,T])
        if n in('div','divu'): return (n,['zero',S,T])
        return None if sa else (n,[R,S,T])
    if op==1:
        n=RI.get(rt)
        return n and ((n,[S,im]) if n[0]=='m' else (n,[S,B]))
    if op in(2,3): return ('j' if op==2 else 'jal',['%08X'%((a&0xF0000000)|(w&0x3FFFFFF)<<2)])
    if op in(4,5,20,21): return ({4:'beq',5:'bne',20:'beql',21:'bnel'}[op],[S,T,B])
    if op in(6,7,22,23): return ({6:'blez',7:'bgtz',22:'blezl',23:'bgtzl'}[op],[S,B])
    if op in IM: return (IM[op],[T,S,im if op in(12,13,14) else sx(im)])
    if op==15: return ('lui',[T,im])
    if op in LS: return (LS[op],[T,(sx(im),S)])
    if op==0x2F: return ('cache',[rt,(sx(im),S)])
    if op==0x33: return ('pref',[rt,(sx(im),S)])
    if op in(0x31,0x39): return ('lwc1' if op==0x31 else 'swc1',['f%d'%rt,(sx(im),S)])
    if op==16:
        if rs==0: return ('mfc0',[T,rd])
        if rs==4: return ('mtc0',[T,rd])
        if rs==8: return ({0:'bc0f',1:'bc0t',2:'bc0fl',3:'bc0tl'}[rt],[B])
        if rs==16: return {24:('eret',[]),56:('ei',[]),57:('di',[])}.get(fu)
        return None
    if op==17:
        f=lambda k:'f%d'%k
        if rs in(0,2,4,6): return ({0:'mfc1',2:'cfc1',4:'mtc1',6:'ctc1'}[rs],[T,rd if rs&2 else f(rd)])
        if rs==8: return ({0:'bc1f',1:'bc1t',2:'bc1fl',3:'bc1tl'}[rt],[B])
        if rs==20: return ('cvt.s.w',[f(sa),f(rd)]) if fu==32 else None
        if rs!=16: return None
        n={0:'add.s',1:'sub.s',2:'mul.s',3:'div.s',22:'rsqrt.s',28:'madd.s',29:'msub.s',40:'max.s',41:'min.s'}.get(fu)
        if n: return (n,[f(sa),f(rd),f(rt)])
        if fu==4: return ('sqrt.s',[f(sa),f(rt)]) if rd==0 else None
        n={5:'abs.s',6:'mov.s',7:'neg.s',36:'cvt.w.s'}.get(fu)
        if n: return (n,[f(sa),f(rd)])
        n={24:'adda.s',25:'suba.s',26:'mula.s',30:'madda.s',31:'msuba.s',48:'c.f.s',50:'c.eq.s',52:'c.lt.s',54:'c.le.s'}.get(fu)
        return n and (n,[f(rd),f(rt)])
    if op==28:
        if fu in(0,1,32,33): return ({0:'madd',1:'maddu',32:'madd1',33:'maddu1'}[fu],[R,S,T])
        if fu==4: return ('plzcw',[R,S])
        if fu in(16,18): return ({16:'mfhi1',18:'mflo1'}[fu],[R])
        if fu in(17,19): return ({17:'mthi1',19:'mtlo1'}[fu],[S])
        if fu in(24,25): return ({24:'mult1',25:'multu1'}[fu],[R,S,T])
        if fu in(26,27): return ({26:'div1',27:'divu1'}[fu],['zero',S,T])
        if fu==48: return ('pmfhl.'+{0:'lw',1:'uw',2:'slw',3:'lh',4:'sh'}[sa],[R]) if sa<5 else None
        if fu==49: return ('pmthl.lw',[S]) if sa==0 else None
        if fu in(52,54,55,60,62,63): return ({52:'psllh',54:'psrlh',55:'psrah',60:'psllw',62:'psrlw',63:'psraw'}[fu],[R,T,sa])
        n={8:M0,40:M1,9:M2,41:M3}.get(fu)
        if n is None: return None
        n=n.get(sa)
        if n is None: return None
        if n in('pabsw','pabsh','pexeh','prevh','pexew','prot3w','pexch','pcpyh','pexcw','pext5','ppac5'): return (n,[R,T])
        if n in('pmfhi','pmflo'): return (n,[R])
        if n in('pmthi','pmtlo'): return (n,[S])
        if n in('pdivw','pdivuw','pdivbw'): return (n,[S,T])
        if n in('psllvw','psrlvw','psravw'): return (n,[R,T,S])
        return (n,[R,S,T])
    x=D.dec(w)
    if x is None: return None
    n,dst,o=x
    if n=='bc2.ni' or n=='bc2.i': return ('bc2?',[])
    return (n+('.'+dst if dst else ''),o)
