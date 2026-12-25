"""host_sndidle.sh: host_sndf.c with ENVX by time and the tick skipping of iop_env.c (-DSKIP=1)"""
import sys
O = sys.argv[1]
s=open('tests/aica/host_sndf.c').read()
def r(a,b,c=1):
    global s
    assert s.count(a)>=1,a[:60]; s=s.replace(a,b)
r('static struct { u32 *img; u32 dst, src, n; int ok; } shw;\n','static uint64_t now_us, tm_next, endt[48]; static u32 tm_per(void);\n#define timer_us_gettime64() now_us\n#define sem_signal(x) ((void)0)\nstatic struct { u32 ticks; } tmx; static int duty, cur_tid; static u32 aica_sd_left(u32 v);\nstatic struct { int wake; } thx[9];\n#include SKIPSRC\n')
r('static int cur; static uint64_t now_us;','static int cur;')
r('int run; uint64_t next; } tm;','int run; } tm;\nstatic u32 tm_per(void) { return (u32)((uint64_t)tm.cmp * tm.pre * 1000 / 36864); }\nstatic unsigned long ran;\nstatic u32 aica_sd_left(u32 v) { if (now_us >= endt[v]) return 0; const u32 l = (u32)(endt[v] - now_us); return v % 5 == 4 ? 0 : v % 5 == 3 ? l : l > 20000 ? l - 20000 : 0; }')
r('IMP(thbase_24) { while','IMP(thbase_24) { if (SKIP) idle_look(); while')
r('tm.next = now_us + 5000','tm_next = now_us + 5000')
r('if (tm.run && now_us >= tm.next) { ','if (tm.run && now_us >= tm_next + (uint64_t)skip * tm_per()) { settle(); ran++; ')
r('tm.next += (uint64_t)tm.cmp * tm.pre * 1000 / 36864;','tm_next += tm_per();')
r('printf("%s %x %x %x\\n", n, a, b, c)','printf("%llu %s %x %x %x\\n", (unsigned long long)now_us, n, a, b, c)')
r('printf("copy %u %016llx\\n", n, (unsigned long long)h64); ','')
r('if (!rnd(150)) note(rnd(48));','')
r('if (v > 47 || !snd[v]) return 0; snd[v]--; return snd[v] ? 1 + rnd(0x7FFF) : 0; }','return v < 48 && now_us < endt[v]; }')
r('snd[c * 24 + i] = 1 + rnd(300);','endt[c * 24 + i] = now_us + rnd(2500) * 1000;')
r('if (a1 >> i & 1 && snd[c * 24 + i] > 9) snd[c * 24 + i] = rnd(9);','if (a1 >> i & 1 && endt[c * 24 + i] > now_us + 40000) endt[c * 24 + i] = now_us + rnd(40) * 1000;')
r('        if (sid == 0x534E4446u) shw.ok = 0;\n','''        if (SKIP) {
            const void *b0;
            if (sid == 0x53465356u && (b0 = sndfi_batch0((void *)(uintptr_t)send))) { memcpy((void *)(uintptr_t)buf, b0, rn); return MW(buf); }
            iop_event();
        }
        if (sid == 0x534E4446u) shw.ok = 0;
''')
r('    if (npkt) { MW(pkt + 0xA00) = (u32)npkt; rpc(0x53465356u, 0, pkt, 0xA40, 0x1C0); npkt = 0; memset((void *)(uintptr_t)pkt, 0, 0xA40); }\n    if (!rnd(6)) MW(mir) = 0xEE000000u | rnd(65536);         /* the EE\'s own write into the status word */\n',
'''    if (SKIP) { settle(); owed(); }
    if (shw.ok) { h64 = 1469598103934665603ull; for (u32 k = 0; k < 0x3080; k++) h64 = (h64 ^ MB(mir + k)) * 1099511628211ull; printf("ee %llu %d %016llx\\n", (unsigned long long)now_us, MB(mir + 1), (unsigned long long)h64); MB(mir + 1) = 1; }
    MW(pkt + 0xA00) = (u32)npkt; rpc(0x53465356u, 0, pkt, 0xA40, 0x1C0); for (int k = 0; k < 0x1C0; k += 4) if (MW(buf + k)) printf("rep %x %x\\n", k, MW(buf + k)); npkt = 0; memset((void *)(uintptr_t)pkt, 0, 0xA40);
''')
r('if (i % 300 < 150 && !rnd(9)) note(rnd(48));','if (i > 2700 && !rnd(9)) { if (SKIP) iop_event(); note(rnd(48)); }')
r('for (u32 k = rnd(4); k; k--)','for (u32 k = rnd(4) ? 0 : rnd(4); k; k--)')
r('if (!rnd(3)) channel(','if (!rnd(40)) { if (SKIP) iop_event(); channel(')
r('511 * rnd(2));','511 * rnd(2)); }')
r('!quiet && !rnd(5)','!quiet && !rnd(20)')
r('key-ons, %lu copies\\n", nf, kons, copies','key-ons, %lu copies, %lu ticks run, %lu left out, counters %u %u\\n", nf, kons, copies, ran, (unsigned long)tmx.ticks, MW((u32)(uintptr_t)sndfi_img - sndfi_lo + 0x1769c), 0')
open(O+'/t.c','w').write(s)
e=open('src/aica/iop_env.c').read()
a=e.index('#define IDLE_MAX'); b=e.index('void iop_ee_poll(void) {')
open(O+'/skip.inc','w').write(e[a:b].replace('tm.ticks','tmx.ticks').replace('th[duty]','thx[duty]'))
a=e.index('#define SH_MIN'); b=e.index('IMP(sifman_7)'); open(O+'/sif.inc','w').write(e[a:b])
