# mutants.py OUT dc_critick.c: one C file with the original and every mutant (each condition of cri_quiet left out or wrong,
# each step of the skipped tick left out), chosen at run time by MUT
import re,sys,os
P=os.path.abspath(sys.argv[2])
s=open(P).read(); M=[]
def m(n,a,b,cnt=1):
    assert s.count(a)>=1,(n,a); M.append((n,s.replace(a,b,cnt)))
z=re.search(r'zero_w\[\] = \{(.*?)\n\};',s,re.S)
for w in re.findall(r'0x00[0-9A-F]{6}|SVM\(\d, \d\)',z[1]):
    t=z[1].replace(w+',','',1); M.append(('zero '+w,s.replace(z[1],t,1)))
q=s[s.index('static int cri_quiet'):s.index('uint32_t __wrap_func_006A61B8')]
def c(n,a,b='0'):
    assert q.count(a)==1,(n,a,q.count(a)); M.append((n,s.replace(q,q.replace(a,b),1)))
c('adxt status','(uint8_t)(S8(h + 1) - 1) < 5'); c('adxt status 5','S8(h + 1) - 1) < 5','S8(h + 1) - 1) < 4'); c('stm 3','S8(st + 1) == 3 || '  ,''); c('stm 4','S8(st + 1) == 4 || ',''); c('adxt b2',' || S8(h + 2) == 2',''); c('dec 3','dc && S8(dc + 1) == 3')
c('sjd a8','(int32_t)W(h + 0xA8) > 0'); c('sjd ac','(int32_t)W(h + 0xAC) > 0'); c('sjd 1',' || S8(h + 1) == 1 || S8(h + 1) == 2)) return',' || S8(h + 1) == 2)) return'); c('sjd 2',' || S8(h + 1) == 1 || S8(h + 1) == 2)) return',' || S8(h + 1) == 1)) return')
for a in ['S8(h + 0x58) == 1','S8(h + 0x5B) != S8(h + 0x5A)','S8(h + 0x54) != S8(h + 0x55)','S8(h + 0x56) != S8(h + 0x57)','S8(h + 0x52) != S8(h + 0x53)','U16(h + 0x50) == 0x100','U16(h + 0x50) == 1)','W(h + 0x30) != W(h + 0x34)','W(h + 0x38) != W(h + 0x3C)','W(h + 0x5C) != W(h + 0x60)','W(h + 0x40) != W(h + 0x48)','W(h + 0x44) != W(h + 0x4C)']: c('rna '+a,a,'0)' if a.endswith('1)') else '0')
c('dtr','S8(h) == 1 && S8(h + 1) == 1) return 0;\n    /* DTX','0) return 0;\n    /* DTX'); c('dtx on','W(0x0079063C) != 1'); c('dtx busy','S8(h + 1) != 1'); c('dtx en','S8(h + 2) != 1'); c('dtx reply','W(W(h + 0xC))'); c('sjx','W(W(h + 4) + 0x18 + 4 * W(h + 0xC))'); c('sjx id','W(h + 0xC) >= 4'); c('rna quiet','!dc_rna_quiet()')
c('aixp','S8(h + 1) == 1 || S8(h + 1) == 2 || (st','0 || (st'); c('aixp 1','S8(h + 1) == 1 || S8(h + 1) == 2 || (st','S8(h + 1) == 2 || (st'); c('aixp 2','S8(h + 1) == 1 || S8(h + 1) == 2 || (st','S8(h + 1) == 1 || (st'); c('aixp stm','(st && S8(st + 1) == 4)')
c('aixt 1','(S8(h + 1) == 1 || (S8(h + 1) == 2 &&','(0 || (S8(h + 1) == 2 &&'); c('aixt 2','(S8(h + 1) == 2 && !S8(h + 3) && W(h + 0x320) <= 1)')
c('drive','S8(0x0078FD98 + 1) == 1 || S8(0x0078FD98 + 1) == 2'); c('dev','f && f != CRI_FN(006BDF60) && f != CRI_FN(006B95A8)'); c('cdv','S8(h) == 1 && W(h + 0x1C)'); c('stm reading','S8(h + 1) == 2 || (!S8(h + 2)','0 || (!S8(h + 2)')
for k in ('49','4A','4B','4C'): c('stm '+k,'S8(h + 0x%s) == 1'%k)
c('svm20','W(SVM(2, 0)) != CRI_FN(006B0878)'); c('svm21','W(SVM(2, 1)) != CRI_FN(006A3F70)'); c('svm40','W(SVM(4, 0)) != CRI_FN(006A3F90)')
c('reissue','adxt_dc_reissue()')
m('vcount','    W(0x00784038) += 1;\n',''); m('main wake','if (W(0x00784D3C) == 1)','if (0)'); m('wake flag','            W(0x00784D3C) = 0;\n',''); m('suspend','if (s != SUSP && s != WSUSP) dc_ps2k_thread_call(0x38, tm, 0);',''); m('E08','    W(0x00784E08) = 0;\n',''); m('D70','if (!++W(0x00784D70)) W(0x00784D74) += 1;',''); m('manual servers','    func_006A4AF8(0, a1','    if (0) func_006A4AF8(0, a1'); m('user cb','if (!cb) return 0;','return 0;'); m('A asleep','dc_ps2k_ee_refer(ta, 0) != WAIT','0'); m('B asleep','dc_ps2k_ee_refer(tb, 0) != WAIT','0'); m('started','(int32_t)W(0x00784CE4) <= 0 || ',''); m('reentry','W(0x00784DFC) || ','')
m('flag left','    W(0x00784DFC) = 0;\n',''); m('m: E08','    W(0x00784E08) = 1;\n',''); m('m: border','W(0x00784D24) | ',''); m('m: cb',' | W(0x008B9B40)',''); m('m: svm6','o |= W(SVM(6, s))','o |= 0'); m('m: asleep','s != WSUSP) return','0) return')
if __name__=='__main__':
    inc=s.index('/* linked address of'); head=s[:inc].replace('#include "dc_rna.h"','#include "%s/dc_rna.h"'%os.path.dirname(P))
    end=s.index('#endif',inc)+7; mac=s[inc:end]; o=[head+mac]
    for i,(n,t) in enumerate([('real',s)]+M):
        b=t[t.index('#endif',t.index('/* linked address of'))+7:]
        for w in ('zero_w','cri_quiet','__wrap_func_006A61B8','__wrap_func_006A6310'): b=re.sub(r'\b%s\b'%w,'%s_%d'%(w,i),b)
        o.append(b)
    N=len(M)+1
    o.append('#define NMUT %d\nstatic const char *const mutname[] = { %s };\n'%(N,', '.join('"%s"'%n for n in ['real']+[m[0] for m in M])))
    o.append('static int (*const mq[])(void) = { %s };\n'%', '.join('cri_quiet_%d'%i for i in range(N)))
    o.append('static uint32_t (*const mw[])(ARGS) = { %s };\nstatic uint32_t (*const ms[])(ARGS) = { %s };\n'%(', '.join('__wrap_func_006A61B8_%d'%i for i in range(N)),', '.join('__wrap_func_006A6310_%d'%i for i in range(N))))
    o.append('static int MUT;\n#define cri_quiet() mq[MUT]()\n#define __wrap_func_006A61B8(...) mw[MUT](__VA_ARGS__)\n#define __wrap_func_006A6310(...) ms[MUT](__VA_ARGS__)\n')
    open(sys.argv[1],'w').write('\n'.join(o)); print(N-1,'mutants')
