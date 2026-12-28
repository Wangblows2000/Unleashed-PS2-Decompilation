# p1 p2 h n1 na nb: the loops alone; since hw-skinl dc_skin_sh4.c has them inside loops over runs (dc_skin_p1, _p2, _n1, _n2), dc_skin_p2 with its 1 / w stored at the top
# looporder.py's results (DIR/NAME.out of tests/vu1/loops/NAME.loop) -> the text of dc_skin_sh4.c's loops: gen.py DIR > text
import re,sys
S=sys.argv[1]+'/'
def loop(f, ren, count, lab='1'):
    t=open(S+f).read().split('! loop\n'); pre=[l for l in t[0].split('\n') if l.startswith('\t')]; body=[l.split('!')[0].rstrip() for l in t[1].split('\n') if l.strip()]
    out=[]
    for l in pre: out.append(l.split('!')[0].rstrip())
    out+= ['\t.align 5', lab+':'] + [l.replace('COUNT',count).replace('1b',lab+'b') for l in body]
    def sub(l):
        return re.sub(r'(?<![a-z0-9])(r\d+)(?!\d)', lambda m: ren.get(m[1],m[1]), l)
    return [l if count in l and l.strip().startswith('dt') else sub(l) for l in out]
save=['\tfmov.s\tfr12,@-r15','\tfmov.s\tfr13,@-r15','\tfmov.s\tfr14,@-r15','\tfmov.s\tfr15,@-r15','\tmov.l\tr8,@-r15']
rest=['\tmov.l\t@r15+,r8','\tfmov.s\t@r15+,fr15','\tfmov.s\t@r15+,fr14','\tfmov.s\t@r15+,fr13','\trts','\tfmov.s\t@r15+,fr12']
consts=['\tfmov.s\t@r4+,fr10','\tfmov.s\t@r4+,fr11','\tfmov.s\t@r4+,fr12','\tfmov.s\t@r4+,fr13','\tfmov.s\t@r4+,fr14','\tfmov.s\t@r4+,fr15','\tmov.l\t@r4+,r0','\tmov.l\t@r4+,r8','\tmov\t#0,r2','\tmov\t#0,r3']
def fn(n): return ['\t.align 5','\t.global _'+n,'_'+n+':']
ab=['\tfmov.s\t@r7+,fr8','\tfmov.s\t@r7+,fr9','\tfmov.s\t@r7+,fr10','\tfmov.s\t@r7+,fr11','\tadd\t#8,r5']
B=[]                                                             # behind dc_skin_e2, each in a section of its own (SEC .. END)
B+=[fn('dc_skin_v1')+ab+loop('v1.out',{'r5':'r4','r6':'r5'},'r6')+['\trts','\tnop']]
B+=[fn('dc_skin_v2')+ab+loop('v2.out',{'r6':'r5'},'r6')+['\trts','\tnop']]
B+=[fn('dc_skin_e2')+['\tmov.l\t@r15,r1','\tmov.l\tr9,@-r15','\tmov\tr4,r3','\tadd\t#32,r3','\tadd\t#-8,r1','\tfschg']+loop('e2.out',{'r6':'r4','r4':'r6'},'r7')+['\tfschg','\trts','\tmov.l\t@r15+,r9']]
B+=[fn('dc_skin_e12')+['\tmov.l\tr8,@-r15','\tmov.l\tr9,@-r15','\tmov.l\tr10,@-r15','\tfmov.s\tfr12,@-r15','\tfmov.s\tfr13,@-r15','\tmov\tr15,r0','\tadd\t#20,r0','\tmov.l\t@r0+,r8','\tmov.l\t@r0+,r10','\tmov.l\t@r0,r0',
  '\tfmov.s\t@r0+,fr8','\tfmov.s\t@r0+,fr9','\tfmov.s\t@r0+,fr10','\tfmov.s\t@r0+,fr11','\tadd\t#-8,r10','\tmov\tr4,r3','\tadd\t#32,r3','\tfschg']+loop('e12.out',{'r6':'r4','r4':'r6'},'r7')+['\tfschg','\tfmov.s\t@r15+,fr13',
  '\tfmov.s\t@r15+,fr12','\tmov.l\t@r15+,r10','\tmov.l\t@r15+,r9','\trts','\tmov.l\t@r15+,r8']]
if len(sys.argv)>2:                                              # gen.py DIR env: these alone
    for b in B:
        n=b[2][1:-1]; print('    SEC(%s)\n'%n+''.join('    "%s\\n"\n'%l for l in b)+'    END(%s)'%n)
    sys.exit()
A=[]
# dc_skin_p1(k r4, u r5, U r6, n r7)
R={'r10':'r0','r11':'r8','r7':'r2','r8':'r3','r13':'r4'}
# the loop's zero and count: r7 -> r2, r8 -> r3
A+=fn('dc_skin_p1')+['\tmov\tr7,r1']+save+consts+['\tmov\tr5,r4','\tadd\t#60,r4','\tadd\t#16,r6']+loop('p1.out',R,'r7')+['\tmov\tr3,r0']+rest
A+=fn('dc_skin_p2')+save+consts+['\tmov\tr6,r4','\tadd\t#4,r4','\tadd\t#16,r6']+loop('p2.out',R,'r7')+['\tmov\tr3,r0']+rest
A+=fn('dc_skin_h')+['\tadd\t#16,r5']+loop('h.out',{'r5':'r4','r6':'r5'},'r6')+['\trts','\tnop']
A+=fn('dc_skin_n1')+['\tadd\t#12,r5']+loop('n1.out',{'r5':'r4','r6':'r5'},'r6')+['\trts','\tnop']
A+=fn('dc_skin_na')+['\tadd\t#12,r5']+loop('na.out',{'r5':'r4','r6':'r5'},'r6')+['\trts','\tnop']
A+=fn('dc_skin_nb')+['\tfmov.s\t@r7,fr9','\tmov\tr5,r7','\tadd\t#12,r5']+loop('nb.out',{'r5':'r4','r6':'r5','r4':'r7'},'r6')+['\trts','\tnop']
A+=fn('dc_skin_nl')+['\tmov\tr5,r6','\tmov\tr4,r5','\tadd\t#12,r5']+loop('nl.out',{},'r6')+['\trts','\tnop']
A+=fn('dc_skin_e')+['\tmov.l\t@r15,r0','\tfmov.s\t@r0+,fr8','\tfmov.s\t@r0+,fr9','\tfmov.s\t@r0+,fr10','\tfmov.s\t@r0+,fr11','\tfschg']+loop('e.out',{'r6':'r4','r4':'r6'},'r7')+['\trts','\tfschg']
# (r3, the strips' words ahead: by hand in dc_skin_e)
cmd=['\tmov\t#-32,r8','\tshll16\tr8','\tshll8\tr8']                  # 0xE0000000
A+=fn('dc_skin_e1')+['\tmov.l\t@r15,r0','\tmov.l\tr8,@-r15','\tfmov.s\t@r0+,fr8','\tfmov.s\t@r0+,fr9','\tmov\tr4,r3','\tfmov.s\t@r0+,fr10','\tadd\t#32,r3','\tfmov.s\t@r0+,fr11']+cmd+['\tfschg']+loop('e1.out',{'r6':'r4','r4':'r6'},'r7')+['\tfschg','\trts','\tmov.l\t@r15+,r8']
A+=fn('dc_skin_e3')+['\tmov.l\t@r15,r0','\tmov.l\tr8,@-r15','\tmov.l\tr9,@-r15','\tfschg']+['\tfmov\t@r0+,xd%d'%k for k in range(0,16,2)]+['\tmov\tr4,r3','\tadd\t#32,r3']+cmd+loop('e3.out',{'r6':'r4','r4':'r6'},'r7')+['\tfschg','\tmov.l\t@r15+,r9','\trts','\tmov.l\t@r15+,r8']
print(''.join('    "%s\\n"\n'%l for l in A if l!='\tmov\tr7,r1'),end='')
