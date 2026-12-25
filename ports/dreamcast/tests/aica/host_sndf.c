#define _GNU_SOURCE
/* Host test: the whole translated SNDFI.IRX (irx2c.py output, SNDFI_SRC) on a deterministic IOP: its threads are
 * coroutines, time is virtual, the 200 Hz handler runs between them, libsd is a stub (ENVX from a seeded generator).
 * Real SE banks (argv[3..], original se_*.dat) are loaded and played through the SFSV request packets of the game with
 * seeded volumes, pans, pitches and stops. Printed: every libsd call and a hash of the EE mirror after every status-block
 * copy (made by iop_env.c's own sif_copy, SIFCOPY_SRC). tests/aica/host_sndf.sh compares the base and the new tree. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <ucontext.h>
#include <sys/mman.h>
#include "iop_rt.h"
u32 iop_v1;
u8 iop_low[0x1000];
static uint64_t rs;
static u32 rnd(u32 n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (u32)(rs >> 33) % n; }
static u8 *lo; static size_t lo_off;
static u32 low(size_t n) { lo_off = (lo_off + 63) & ~(size_t)63; u32 a = (u32)(uintptr_t)(lo + lo_off); lo_off += n; return a; }
void iop_trap(u32 a, u32 b) { printf("trap %x %u\n", a, b); exit(3); }
void iop_break(u32 a) { printf("break %x\n", a); exit(3); }
void iop_syscall(u32 a) { printf("syscall %x\n", a); exit(3); }
void iop_badjump(u32 a, u32 b) { printf("badjump %x %x\n", a, b); exit(3); }

static struct { u32 *img; u32 dst, src, n; int ok; } shw;
#ifdef NEW_LOG
void iop_dm_check(u32 off);
void iop_mark(const void *p, u32 n) {
    u32 a = (u32)(uintptr_t)p - ((u32)(uintptr_t)sndfi_img - sndfi_lo + sndfi_dm_lo);
    for (u32 i = 0; i < n; i++) if (a + i < IOP_DM_N * 32) iop_dm[(a + i) >> 5] = 1;
}
#else
static void iop_mark(const void *p, u32 n) { (void)p; (void)n; }
#endif
#include SIFCOPY_SRC

/* threads */
static struct { u32 entry, stk, sz, arg, wake; uint64_t until; int used, run; ucontext_t c; char *hs; } th[9];
static ucontext_t mainc; static int cur; static uint64_t now_us;
static struct { u32 h, arg, cmp, pre; int run; uint64_t next; } tm;
static u32 srv_f[4], srv_b[4], srv_s[4]; static int nsrv, srv_t[4];
static uint64_t h64;
static void ev(const char *n, u32 a, u32 b, u32 c) { printf("%s %x %x %x\n", n, a, b, c); }
static void yield(void) { int me = cur; swapcontext(&th[me].c, &mainc); cur = me; }
static void tramp(void) { int t = cur; sndfi_call(th[t].entry, th[t].arg, 0, 0, 0, th[t].stk + th[t].sz - 0x10); th[t].run = 0; yield(); }
IMP(sysmem_4) { u32 p = low(a1); return p; }
IMP(sysmem_5) { return 0; }
IMP(intrman_17) { if (a0) MW(a0) = 0; return 0; }
IMP(intrman_18) { return 0; } IMP(loadcore_6) { return 0; } IMP(loadcore_7) { return 0; }
IMP(sysclib_12) { memcpy((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2); iop_mark((void *)(uintptr_t)a0, a2); return a0; }
IMP(sysclib_14) { memset((void *)(uintptr_t)a0, (int)a1, a2); iop_mark((void *)(uintptr_t)a0, a2); return a0; }
IMP(stdio_4) { return 0; }
IMP(thbase_4) { for (int i = 1; i < 9; i++) if (!th[i].used) { th[i].used = 1; th[i].entry = MW(a0 + 8); th[i].sz = MW(a0 + 12); th[i].stk = low(th[i].sz + 256); return (u32)i; } return -1; }
IMP(thbase_6) { th[a0].arg = a1; th[a0].run = 1; th[a0].hs = malloc(1 << 18); getcontext(&th[a0].c); th[a0].c.uc_stack.ss_sp = th[a0].hs; th[a0].c.uc_stack.ss_size = 1 << 18; makecontext(&th[a0].c, tramp, 0); th[a0].wake = 1; return 0; }
IMP(thbase_5) { return 0; } IMP(thbase_10) { return 0; } IMP(thbase_20) { return (u32)cur; }
IMP(thbase_24) { while (!th[cur].wake) yield(); th[cur].wake--; return 0; }
IMP(thbase_26) { th[a0].wake++; return 0; }
IMP(thbase_33) { th[cur].until = now_us + (a0 < 1000 ? 1000 : a0); while (now_us < th[cur].until) yield(); return 0; }
IMP(thbase_34) { uint64_t c = now_us * 36864ull / 1000; MW(a0) = (u32)c; MW(a0 + 4) = (u32)(c >> 32); return 0; }
IMP(thbase_40) { uint64_t c = (uint64_t)MW(a0) | (uint64_t)MW(a0 + 4) << 32, us = c * 1000 / 36864; MW(a1) = (u32)(us / 1000000); MW(a2) = (u32)(us % 1000000); return 0; }
IMP(timrman_4) { tm.pre = a2 ? a2 : 1; return 1; } IMP(timrman_6) { tm.run = 0; return 0; } IMP(timrman_22) { if (a3) tm.pre = a3; return 0; }
IMP(timrman_20) { tm.cmp = a1; tm.h = a2; tm.arg = a3; return 0; } IMP(timrman_23) { tm.run = 1; tm.next = now_us + 5000; return 0; }
IMP(sifcmd_14) { return 0; } IMP(sifcmd_19) { return 0; } IMP(sifcmd_24) { return 0; } IMP(sifcmd_25) { return 0; }
IMP(sifcmd_17) { srv_s[nsrv] = a1; srv_f[nsrv] = a2; srv_b[nsrv] = a3; srv_t[nsrv++] = cur; return 0; }
IMP(sifcmd_22) { for (;;) yield(); }
static unsigned long copies;
IMP(sifman_7) {
    for (u32 i = 0; i < a1; i++) {
        u32 d = MW(a0 + i * 16 + 4), n = MW(a0 + i * 16 + 8);
        sif_copy((void *)(uintptr_t)d, (void *)(uintptr_t)MW(a0 + i * 16), n);
        const u8 *b = (const u8 *)(uintptr_t)d; h64 = 1469598103934665603ull;
        for (u32 k = 0; k < n; k++) h64 = (h64 ^ b[k]) * 1099511628211ull;
        printf("copy %u %016llx\n", n, (unsigned long long)h64); copies++;
    }
    return 1;
}
IMP(sifman_8) { return (u32)-1; }
/* libsd: a voice sounds for a seeded number of ENVX polls after its key-on */
static u32 snd[48], par[48][8]; static unsigned long kons;
IMP(libsd_4) { return 0; } IMP(libsd_11) { return 0; } IMP(libsd_19) { return 1; } IMP(libsd_23) { return 0; }
IMP(libsd_17) { ev("vt", a1, a2, a3); return 0; }
IMP(libsd_5) { ev("par", a0 & 0xFFFF, a1 & 0xFFFF, 0); u32 v = (a0 & 1) * 24 + (a0 >> 1 & 31); if (v < 48 && (a0 >> 8 & 255) < 5) par[v][a0 >> 8 & 7] = a1; return 0; }
static void note(u32 k);
IMP(libsd_6) { if (!rnd(150)) note(rnd(48));       /* a note that starts within the sound thread's pass, between its two loops over the notes */
              u32 v = (a0 & 1) * 24 + (a0 >> 1 & 31); if ((a0 >> 8 & 255) == 5) { if (v > 47 || !snd[v]) return 0; snd[v]--; return snd[v] ? 1 + rnd(0x7FFF) : 0; } return v < 48 ? par[v][a0 >> 8 & 7] & 0xFFFF : 0; }
IMP(libsd_7) { ev("sw", a0 & 0xFFFF, a1, 0); u32 c = a0 & 1; if ((a0 >> 8 & 255) == 0x15) for (int i = 0; i < 24; i++) if (a1 >> i & 1) { snd[c * 24 + i] = 1 + rnd(300); kons++; }
              if ((a0 >> 8 & 255) == 0x16) for (int i = 0; i < 24; i++) if (a1 >> i & 1 && snd[c * 24 + i] > 9) snd[c * 24 + i] = rnd(9); return 0; }
IMP(libsd_8) { return (a0 >> 8 & 255) == 0x17 ? 0 : 0xFFFFFF; }
IMP(libsd_9) { ev("adr", a0 & 0xFFFF, a1, 0); return 0; }

static void threads(void) { for (int i = 1; i < 9; i++) if (th[i].run) { cur = i; swapcontext(&mainc, &th[i].c); cur = 0; } }
static void run_us(u32 us) {
    uint64_t end = now_us + us;
    while (now_us < end) {
        now_us += 1000;
        if (tm.run && now_us >= tm.next) { u32 r = sndfi_call(tm.h, tm.arg, 0, 0, 0, th[0].stk + 0x2000 - 0x10); if (r) tm.cmp = r; tm.next += (uint64_t)tm.cmp * tm.pre * 1000 / 36864; }
        threads();
    }
}
static u32 buf, pkt, mir; static int npkt;
static u32 rpc(u32 sid, u32 fno, u32 send, u32 n, u32 rn) {
    for (int i = 0; i < nsrv; i++) if (srv_s[i] == sid) {
        if (sid == 0x534E4446u) shw.ok = 0;
        cur = srv_t[i];
        if (n) { memcpy((void *)(uintptr_t)srv_b[i], (void *)(uintptr_t)send, n); iop_mark((void *)(uintptr_t)srv_b[i], n); }
        u32 r = sndfi_call(srv_f[i], fno, srv_b[i], n, 0, th[cur].stk + th[cur].sz - 0x100);
        cur = 0;
        if (rn && r) memcpy((void *)(uintptr_t)buf, (void *)(uintptr_t)r, rn);
        return MW(buf);
    }
    printf("no server %x\n", sid); exit(3);
}
static u32 sndf(u32 fno, const u32 *a, int n, u32 rn) { memset((void *)(uintptr_t)buf, 0, 0x40); if (n) memcpy((void *)(uintptr_t)buf, a, n * 4u); return rpc(0x534E4446u, fno, buf, n * 4u, rn); }
static void q(u16 cmd, u16 a1, u32 a2, u32 a3, u32 t0, u32 t1) { if (npkt >= 100) return; u8 *e = (u8 *)(uintptr_t)pkt + 20 * npkt++; memcpy(e, &cmd, 2); memcpy(e + 2, &a1, 2); memcpy(e + 4, &a2, 4); memcpy(e + 8, &a3, 4); memcpy(e + 12, &t0, 4); memcpy(e + 16, &t1, 4); }
static void frame(void) {
    if (npkt) { MW(pkt + 0xA00) = (u32)npkt; rpc(0x53465356u, 0, pkt, 0xA40, 0x1C0); npkt = 0; memset((void *)(uintptr_t)pkt, 0, 0xA40); }
    if (!rnd(6)) MW(mir) = 0xEE000000u | rnd(65536);         /* the EE's own write into the status word */
    run_us(16000 + rnd(2) * 1000);
}
/* What a MIDI message does to the channel table (28-byte entry k, bytes 2 and 4): a store that the store log sees. */
static void channel(u32 k) { u8 *c = (u8 *)sndfi_img - sndfi_lo + 0x179E0 + 6024 + 28 * k; c[2] = (u8)rnd(128); iop_mark(c + 2, 1); c[4] = (u8)rnd(128); iop_mark(c + 4, 1); }
/* A note of the sequencer (44-byte record k at +8972 of the status block), as its commands leave it: counts down by its rate, reads
 * the end mark and frees itself. The game's banks hold no sequence, so no request makes one. */
static u32 endmark;
static void note(u32 k) {
    u8 *c = (u8 *)sndfi_img - sndfi_lo + 0x1318C + 8972 + 44 * k; if (c[0]) return;
    *(u32 *)(c + 4) = 0x100 + rnd(0x400); *(u32 *)(c + 12) = rnd(2) ? rnd(0x8000) : 0;      /* 0: ends in the pass that finds it */
    *(u32 *)(c + 20) = 0xFF000000u; *(u32 *)(c + 24) = endmark; iop_mark(c + 4, 24);
    c[42] = (u8)rnd(48); iop_mark(c + 42, 1); c[0] = (u8)(rnd(4) ? 8 : 9); iop_mark(c, 1);
}
int main(int argc, char **argv) {
    int nf = atoi(argv[1]); rs = strtoull(argv[2], 0, 0);
    lo = mmap((void *)0x30000000, 1 << 24, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    /* the rest of the 2 MB of IOP RAM behind the module: commands to a stale slot store through a wrong index there */
    mmap((void *)0x20040000, 0x1C0000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    th[0].stk = low(0x2100); buf = low(0x1000); pkt = low(0xA40); mir = low(0x3080); endmark = low(4); MB(endmark) = 0xFF;
    sndfi_relocate();
    sndfi_call(sndfi_entry(), 0, 0, 0, 0, th[0].stk + 0x2000 - 0x10);
    run_us(20000);
    u32 a1300[6] = { 0x32000, 0, 0, 1, 0, 0 }, a100[2] = { 48000, 0 };
    sndf(0x1300, a1300, 6, 4); sndf(0x100, a100, 2, 8); u32 base = MW(buf + 4);
    sndf(0x1600, &mir, 1, 4);
    int nb = argc - 3; u32 sizes[0x60] = { 0 }, bp[8], off = 0;
    for (int b = 0; b < nb; b++) {
        FILE *f = fopen(argv[3 + b], "rb"); fseek(f, 0, SEEK_END); long n = ftell(f); rewind(f);
        bp[b] = low((size_t)n); if (fread((void *)(uintptr_t)bp[b], 1, (size_t)n, f) != (size_t)n) return 2; fclose(f);
        sizes[b] = (MW(bp[b] + 16) + 31) & ~31u; sizes[0x30 + b] = (MW(bp[b] + 24) + 63) & ~63u;
        q(1, (u16)b, 0, 0, 0xA0001100u, 0); sndf(0x700u | b, NULL, 0, 4);
    }
    frame(); sndf(0x300, sizes, 0x60, 4);
    for (int b = 0; b < nb; b++) { memcpy((void *)(uintptr_t)(base + off), (void *)(uintptr_t)bp[b], MW(bp[b] + 16)); iop_mark((void *)(uintptr_t)(base + off), MW(bp[b] + 16)); sndf(0xA00u | b, NULL, 0, 4); off += sizes[b]; }
    static const u16 id[2] = { 0x07ae, 0x08ae }; static const u32 op[8] = { 0x1200, 0x1C00, 0x1000, 0x1100, 0x1800, 0x1A00, 0x1D00, 0x1F00 };
    int slot = 0; u32 started = 0;
    for (int i = 0; i < nf; i++) {
        int quiet = i / 300 & 1;                                  /* stretches in which every slot is stopped */
        if (quiet && i % 300 < 28 && started >> (i % 300) & 1) q(3, 0xFFFF, 0x1100, (u32)(i % 300), 0, 0);
        if (i % 300 < 150 && !rnd(9)) note(rnd(48));              /* else none but the ones that start within a pass */
        if (!rnd(3)) channel(rnd(8) ? rnd(512) : 511 * rnd(2));
        if (!quiet && !rnd(5)) { slot = (int)rnd(28); started |= 1u << slot; int b = (int)rnd(2); q(3, 0xFFFF, 0xF00, (u32)slot, rnd(b ? 24 : 11) << 16 | id[b], 0); q(3, 0xFFFF, 0x1200, (u32)slot, 0x2D, 0x40); q(3, 0xFFFF, 0x1C00, (u32)slot, rnd(128), 0); q(3, 0xFFFF, 0x1000, (u32)slot, 0, 0); }
        for (u32 k = rnd(4); k; k--) { u32 sl = rnd(28); if (!quiet && started >> sl & 1) q(3, 0xFFFF, op[rnd(8)], sl, rnd(128), rnd(128)); }   /* a slot that never had a request has no voice record */
        if (!rnd(400)) sndf(0x1600, &mir, 1, 4);                 /* an SNDF RPC: shadow dropped */
        frame();
    }
    fprintf(stderr, "host_sndf: %d frames, %lu key-ons, %lu copies\n", nf, kons, copies);
    return 0;
}
