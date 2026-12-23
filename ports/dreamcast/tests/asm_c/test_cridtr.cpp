/* Host part of tests/asm_c/test_cridtr.sh: src/platform/dc_cridtr.c against the translated originals (bin2asm + mips2c
 * of SLUS_218.46 with the game's argmask rows and hot-indirect list: func_006BF8B8, func_006C4380, func_006C3450 (+
 * 0x6C34B0, the 0x6C1518 / 0x6C1530 thunks), func_006C5078). PS2 window 0x00700000-0x01100000 mapped at its own
 * address; the natives run on a stack inside the low 4 GiB (ucontext), as their stack addresses go to callees as u32.
 * Out-of-line callees are recording stubs: SJ lock / unlock (0x6C48F8 / 0x6C4910; the lock also rewrites stream / list
 * state, so reads made before it would differ), error report 0x6C2DC8, chunk split 0x6C3BA8 (logs the chunk it gets
 * and where the outputs go relative to it), and every computed target (GetChunk: logs, fills the chunk, sometimes
 * rewrites the stream entry; server callbacks: log the busy flags, sometimes rewrite the next table entry); the
 * resolvers log address and upper halves. Values come from a per-pass generator (the same sequence when the calls
 * match). Compared: the touched memory ranges, v0, the call logs.
 * Drains also run with the native SJ lock installed (g_nat: the lock stubs then keep both nests and are silent where the
 * pair is nested in a held lock) over SJs whose GetChunk is 0x6C3450 itself, so the native drain's inline GetChunk is
 * compared with the original's lock / body / unlock. func_006B8F98 (DTX exchange) with 0x65B188 / 0x65B0C0 translated:
 * the set-DMA syscall logs its descriptors, sometimes fails (id 0) and rewrites the handle, as do the callbacks; the
 * cache purges are silent (the native has none); v0 is not compared (its only caller drops it). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define M8(a) (*(volatile u8 *)(uintptr_t)(a))
#define FA u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
#define BFH   0x0079AD40u   /* 6BF8B8 handles (16 x 0x64) */
#define BFT   0x00797940u   /* 6BF8B8 lookup, indexed downwards */
#define STR   0x007A17C0u   /* 6C4380 streams (32 x 20) */
#define SRVF  0x007A2348u   /* 6C5078 busy flags */
#define SRVC  0x007A2328u   /* 6C5078 counters */
#define SRVT  0x008BC640u   /* 6C5078 tables (72 bytes each) */
#define OUTB  0x00900000u   /* 6BF8B8 out (count + events) */
#define OUT4  0x00904000u   /* 6C4380 out */
#define SJS   0x00905000u   /* 4 SJ objects (0x40) */
#define VT    0x00905200u   /* their vtable */
#define SJO   0x00906000u   /* 6C3450 SJ */
#define NODE  0x00906100u   /* 8 list nodes (16) */
#define CK    0x00906300u
#define FN_GC 0x00A80000u   /* computed-call targets */
#define FN_E  0x00A80200u
#define FN_CB 0x00A80100u   /* + 0x10 k */
#define FN_R  0x00A80300u   /* 6B8F98 receive / send callback */
#define FN_S  0x00A80310u
#define VT2   0x00905300u   /* vtable whose GetChunk is func_006C3450 */
#define SN    0x00905400u   /* 32 nodes (16) of the drained SJs */
#define DTX   0x00790650u   /* 6B8F98 handles (2 x 0x44) */
#define DBUF  0x00901000u   /* its buffers (0x100), trailers +0xC0 */
#define NEST  0x00784D20u
#define SJN   0x007A2320u
static const u32 rng[][2] = { { 0x00797500u, 0x440 }, { BFH, 0x640 }, { STR, 0x280 }, { 0x007A2320u, 0x40 },
                              { SRVT, 0x120 }, { OUTB, 0x6400 }, { 0x008BC8C0u, 0x10 }, { NEST, 4 },
                              { 0x00790600u, 0x100 }, { 0x0077BF78u, 4 }, { 0x008A5C60u, 4 } };
#define NR (sizeof rng / sizeof rng[0])
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
u32 func_006BF8B8(FA); u32 __wrap_func_006BF8B8(FA);
u32 func_006C4380(FA); u32 __wrap_func_006C4380(FA);
u32 func_006C3450(FA); u32 __wrap_func_006C3450(FA);
u32 func_006C5078(FA); u32 __wrap_func_006C5078(FA);
u32 func_006B8F98(FA); u32 __wrap_func_006B8F98(FA);
int32_t dc_cri_adxps2_lock(void) { abort(); }     /* only their addresses are used */
int32_t dc_cri_adxps2_unlock(void) { abort(); }
volatile int dc_ps2k_pending;
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u64 ps;
static u32 prnd(void) { ps ^= ps << 13; ps ^= ps >> 7; ps ^= ps << 17; return (u32)(ps >> 16); }
static u32 fb(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static f32 bf(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }

#define LOGN 1024
static u32 lg[2][LOGN][8], nlg[2], pass_, lost;
static void logc(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0, u32 e = 0, u32 f = 0, u32 g = 0) {
    if (nlg[pass_] >= LOGN) { lost++; return; }
    u32 *L = lg[pass_][nlg[pass_]++];
    L[0] = id; L[1] = a; L[2] = b; L[3] = c; L[4] = d; L[5] = e; L[6] = f; L[7] = g;
}
static u32 th(u32 t0, u32 t1, u32 t2, u32 t3) { return t0 ^ t1 * 3u ^ t2 * 5u ^ t3 * 7u; }
static u32 fh(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    return fb(a) ^ fb(b) * 3u ^ fb(c) * 5u ^ fb(d) * 7u ^ fb(e) * 11u ^ fb(f) * 13u ^ fb(g) * 17u ^ fb(h) * 19u;
}
static void stream_poke(void) {   /* state another EE thread could change while the caller is in a lock / callback */
    const u32 r = prnd() % 8, s = STR + 20 * (prnd() % 32);
    if (r == 0) M8(s) = prnd() % 2;
    else if (r == 1) M8(s + 0xC) = prnd();
    else if (r == 2) M32(s + 0x10) = prnd();
    else if (r == 3) M16(s + 2) = prnd();
}
static int g_nat;   /* native SJ lock / unlock installed: nests kept, a pair nested in a held lock silent */
static int g_drain;  /* 6C4380 over 0x6C3450: it passes four arguments, a3 its stack chunk: the rest is not compared */
static int nested(void) { return g_nat && (int32_t)M32(NEST) > 0 && (int32_t)M32(SJN) > 0; }
static void dtx_poke(void) {
    const u32 r = prnd() % 10, h = DTX + 0x44 * (prnd() % 2);
    if (r == 0) M8(h + prnd() % 3) = prnd() % 2;
    else if (r == 1) M32(h + 8) = prnd() % 8 - 3;
    else if (r == 2) M32(h + 0xC) = 0x20000000u * (prnd() % 2) + DBUF + 0x100 * (prnd() % 4);
    else if (r == 3) M32(h + 0x14) = DBUF + 0x100 * (prnd() % 4) + 0xC0;
    else if (r == 4) M32(0x0077BF78u) = prnd() % 2;
    else if (r == 5) M32(0x0079063Cu) = prnd() % 2;
    else if (r == 6) M32(h + 0x30 + 4 * (prnd() % 4)) = prnd();
    else if (r == 7) M32(0x008A5C60u) = prnd();
    if (prnd() % 2) M32(DBUF + 0x100 * (prnd() % 4) + 0xC0 + 0x3C) = prnd() % 8 - 3;
}
static u32 dma_stub(const u32 *d, u32 n) {
    logc(12, n, d[0], d[1], d[2], d[3]);
    if (n > 1) logc(13, d[4], d[5], d[6], d[7]);
    dtx_poke();
    const u32 r = prnd() % 4 ? prnd() | 1 : 0;
    if (dc_ps2k_pending) logc(14);
    return r;
}
extern "C" {
u32 dc_ps2k_sif_setdma(const u32 *d, u32 n) { return dma_stub(d, n); }
void dc_ps2k_thread_poll(void) { }   /* logged by dma_stub, as ps2_syscall polls after the service */
u32 func_00658620(u32 d, u32 n, u32, u32, u32) { return dma_stub((const u32 *)(uintptr_t)d, n); }
u32 func_00658630(u32, u32, u32, u32, u32) { abort(); }
u32 func_00658C98(u32, u32) { return 0; }
u32 func_00658B58(u32, u32) { return 0; }
u32 func_006624A0(u32) { return 1; }
u32 func_006624F0(void) { return 0; }
u32 func_0067EB10(u32 d, u32 s, u32 n) { memcpy((void *)(uintptr_t)d, (void *)(uintptr_t)s, n); return d; }
static u32 dcb_stub(u32 a0, u32 a1, u32 a2, u32, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15,
                    f32 f16, f32 f17, f32 f18, f32 f19) {
    logc(15, a0, a1, a2, th(t0, t1, t2, t3), fh(f12, f13, f14, f15, f16, f17, f18, f19), M32(DTX + 8), M32(DTX + 0x4C));
    dtx_poke();
    return prnd();
}
u32 func_006C48F8(u32, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15,
                  f32 f16, f32 f17, f32 f18, f32 f19) {
    const int in = nested();
    if (g_nat) { M32(NEST) = M32(NEST) + 1; if (!M32(SJN)) M32(SJN + 4) = 1; M32(SJN) = M32(SJN) + 1; if (in) return 0; }
    if (g_drain) logc(1, a1, a2); else logc(1, a1, a2, a3, th(t0, t1, t2, t3), fh(f12, f13, f14, f15, f16, f17, f18, f19));
    stream_poke();
    if (prnd() % 4 == 0) M32(SJO + 0x18 + 4 * (prnd() % 4)) = prnd() % 3 ? NODE + 16 * (prnd() % 8) : 0;
    if (prnd() % 8 == 0) M8(SJO + 4) = prnd() % 4 == 0 ? 0 : 1;
    return prnd();
}
u32 func_006C4910(FA) {
    if (g_nat) { M32(SJN) = M32(SJN) - 1; if (!M32(SJN)) M32(SJN + 4) = 0; M32(NEST) = M32(NEST) - 1; if (nested()) return 0; }
    logc(2); return prnd();
}
u32 func_006C2DC8(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15,
                  f32 f16, f32 f17, f32 f18, f32 f19) {
    if (g_drain) logc(3, a0, a1, a2); else logc(3, a0, a1, a2, a3, th(t0, t1, t2, t3), fh(f12, f13, f14, f15, f16, f17, f18, f19));
    return prnd();
}
u32 func_006C3BA8(u32 a0, u32 a1, u32 a2, u32 a3) {
    logc(4, M32(a0), M32(a0 + 4), a1, a2 == a0, a3 - a0);
    M32(a2) = prnd(); M32(a2 + 4) = prnd(); M32(a3) = prnd(); M32(a3 + 4) = prnd();
    return prnd();
}
static int g_gcfull;   /* GetChunk nearly always has data: the 0x80-entry stop */
static u32 gc_stub(u32 a0, u32 a1, u32 a2, u32 a3) {   /* SJ GetChunk */
    logc(5, a0, a1, a2);
    M32(a3) = prnd(); M32(a3 + 4) = prnd() % (g_gcfull ? 64 : 3) ? prnd() | 1 : 0;
    if (prnd() % 4 == 0) stream_poke();
    return prnd();
}
static u32 e_stub(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15,
                  f32 f16, f32 f17, f32 f18, f32 f19) {
    if (g_drain) logc(6, a0, a1, a2); else logc(6, a0, a1, a2, a3, th(t0, t1, t2, t3), fh(f12, f13, f14, f15, f16, f17, f18, f19));
    return prnd();
}
static u32 cb_stub(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15,
                   f32 f16, f32 f17, f32 f18, f32 f19) {
    logc(7, a0, a1, a2, a3, th(t0, t1, t2, t3), fh(f12, f13, f14, f15, f16, f17, f18, f19),
         M32(SRVF) | M32(SRVF + 4) << 1 | M32(SRVF + 8) << 2 | M32(SRVF + 12) << 3);
    if (prnd() % 4 == 0) {   /* rewrite an entry of a table (the caller reads the next fn / arg after the call) */
        const u32 t = SRVT + 72 * (prnd() % 4) + 12 * (prnd() % 6);
        M32(t) = prnd() % 2 ? 0 : FN_CB + 0x10 * (prnd() % 3); M32(t + 4) = prnd();
    }
    return prnd() & (prnd() | 0xF0F0F0F0u);
}
#define GC_ORIG ((u32)(uintptr_t)&func_006C3450)   /* resolved silently: the native runs it inline */
static void *target(u32 a) {
    if (a == FN_GC) return (void *)gc_stub;
    if (a == FN_E) return (void *)e_stub;
    if (a == FN_R || a == FN_S) return (void *)dcb_stub;
    if (a == GC_ORIG) return (void *)func_006C3450;
    if (a >= FN_CB && a < FN_CB + 0x30 && !(a & 15)) return (void *)cb_stub;
    printf("test_cridtr: computed call to %08x\n", a); exit(3);
}
void *mips_resolve(u32 a) { logc(8, a); return target(a); }
void *mips_resolve_w(u32 a, u32 h1, u32 h2, u32 h3) { logc(9, a, h1, h2, h3); return target(a); }
void *dc_ic_miss(void *, u32 a) { if (a != GC_ORIG) logc(10, a); return target(a); }
void *dc_ic_miss_w(void *, u32 a, u32 h1, u32 h2, u32 h3) { logc(11, a, h1, h2, h3); return target(a); }
}

/* natives on a low stack */
static ucontext_t uc_main, uc_nat;
static u8 nat_stack[1 << 18] __attribute__((aligned(16)));
static u32 (*nat_fn)(FA); static u32 nat_a[8], nat_ret; static f32 nat_f[8];
static void nat_tramp(void) {
    nat_ret = nat_fn(nat_a[0], nat_a[1], nat_a[2], nat_a[3], nat_a[4], nat_a[5], nat_a[6], nat_a[7], nat_f[0], nat_f[1],
                     nat_f[2], nat_f[3], nat_f[4], nat_f[5], nat_f[6], nat_f[7]);
}
static u32 call_native(u32 (*fn)(FA), const u32 *a, const f32 *f) {
    nat_fn = fn; memcpy(nat_a, a, sizeof nat_a); memcpy(nat_f, f, sizeof nat_f);
    getcontext(&uc_nat);
    uc_nat.uc_stack.ss_sp = nat_stack; uc_nat.uc_stack.ss_size = sizeof nat_stack; uc_nat.uc_link = &uc_main;
    makecontext(&uc_nat, nat_tramp, 0);
    swapcontext(&uc_main, &uc_nat);
    return nat_ret;
}

static u8 s0[NR][0x6400], s1[NR][0x6400];
static void snap(u8 (*s)[0x6400]) { for (u32 i = 0; i < NR; i++) memcpy(s[i], (void *)(uintptr_t)rng[i][0], rng[i][1]); }
static void put(u8 (*s)[0x6400]) { for (u32 i = 0; i < NR; i++) memcpy((void *)(uintptr_t)rng[i][0], s[i], rng[i][1]); }
static long fails, cases[5], calls[5], natd;
static const char *nm[5] = { "006BF8B8", "006C4380", "006C3450", "006C5078", "006B8F98" };
static void run(int which, u32 seed) {
    u32 a[8]; f32 f[8];
    for (int i = 0; i < 8; i++) { a[i] = rnd(); f[i] = bf(rnd() & 0xBFFFFFFFu); }
    g_gcfull = rnd() % 8 == 0; g_drain = which == 1;
    if (which == 0) a[1] = OUTB;
    else if (which == 1) a[1] = OUT4;
    else if (which == 2) {
        const u32 k = rnd() % 16;
        a[0] = k == 0 ? 0 : SJO; a[3] = CK;
        a[1] = k == 1 ? 4 + rnd() % 3 : k == 2 ? (u32)-(int32_t)(rnd() % 4 + 1) : rnd() % 4;
        a[2] = rnd() % 3 ? (rnd() % 2 ? 0x7FFFFFFFu : rnd() % 0x200) : rnd();
    } else if (which == 4) a[0] = DTX + 0x44 * (rnd() % 2);
    else a[0] = rnd() % 4;
    natd += which == 1 && g_nat;
    u32 (*const orig[5])(FA) = { func_006BF8B8, func_006C4380, func_006C3450, func_006C5078, func_006B8F98 };
    u32 (*const nat[5])(FA) = { __wrap_func_006BF8B8, __wrap_func_006C4380, __wrap_func_006C3450, __wrap_func_006C5078,
                                 __wrap_func_006B8F98 };
    snap(s0);
    u32 r[2];
    for (int p = 0; p < 2; p++) {
        put(s0);
        pass_ = p; nlg[p] = 0;
        if (g_drain) {   /* a closed SJ's GetChunk leaves the chunk as it was: the same stack before the first one */
            memset(h_stack + sizeof h_stack - 1024, 0, 1024); memset(nat_stack + sizeof nat_stack - 2048, 0, 2048); }
         ps = seed * 0x2545F4914F6CDD1Dull + 11; h_sp = 0;
        r[p] = p ? call_native(nat[which], a, f)
                 : orig[which](a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
        if (!p) snap(s1);
    }
    cases[which]++; calls[which] += nlg[0];
    int dm = 0; u32 at = 0, x0 = 0, x1 = 0;
    for (u32 i = 0; i < NR && !dm; i++)
        for (u32 k = 0; k < rng[i][1]; k += 4)
            if (memcmp(s1[i] + k, (void *)(uintptr_t)(rng[i][0] + k), 4)) {
                dm = 1; at = rng[i][0] + k; memcpy(&x0, s1[i] + k, 4); x1 = M32(at); break;
            }
    const int dl = nlg[0] != nlg[1] || memcmp(lg[0], lg[1], sizeof lg[0][0] * nlg[0]);
    if ((dm || dl || (which != 4 && r[0] != r[1])) && fails++ < 12) {
        printf("test_cridtr: %s MISMATCH seed %u: memory %d, calls %u / %u%s, v0 %08x / %08x\n", nm[which], seed, dm,
               nlg[0], nlg[1], dl ? " (differ)" : "", r[0], r[1]);
        if (dm) printf("  first difference at %08x: %08x / %08x\n", at, x0, x1);
        for (u32 k = 0; dl && k < nlg[0] && k < nlg[1]; k++)
            if (memcmp(lg[0][k], lg[1][k], sizeof lg[0][k])) {
                printf("  call %u: %x %08x %08x %08x %08x / %x %08x %08x %08x %08x\n", k, lg[0][k][0], lg[0][k][1],
                       lg[0][k][2], lg[0][k][3], lg[0][k][4], lg[1][k][0], lg[1][k][1], lg[1][k][2], lg[1][k][3],
                       lg[1][k][4]);
                break;
            }
    }
}
static u32 eqor(u32 v) { return rnd() % 2 ? v : rnd(); }   /* equal to the shadow half the time */
static void fill(void) {
    for (u32 i = 0; i < NR; i++) for (u32 k = 0; k < rng[i][1]; k += 4) M32(rng[i][0] + k) = rnd();
    /* 6BF8B8 handles */
    for (u32 j = 0; j < 16; j++) {   /* field values keep every store inside the handle and the lookup in range */
        const u32 h = BFH + 0x64 * j;
        M8(h) = rnd() % 4 ? 1 : rnd() % 3;
        for (u32 c = 0; c < 4; c++) M32(h + 0x40 + 4 * c) = rnd() % 4;
        if (rnd() % 2) M32(h + 0x48) = (rnd() % 6) << 16 | rnd() % 4;   /* copied over +0x50: new channel count */
        M16(h + 0x50) = rnd() % 3 == 0 ? 0x100 : rnd() % 3 == 0 ? 1 : rnd() % 4;
        for (u32 o = 0x52; o < 0x58; o += 2) { M8(o + h) = rnd() % 8 - 3; M8(o + h + 1) = rnd() % 2 ? M8(o + h) : rnd() % 8 - 3; }
        M8(h + 0x5B) = rnd() % 8; M8(h + 0x5A) = rnd() % 2 ? M8(h + 0x5B) : rnd() % 8;
        const u32 k = rnd() % 5;
        M8(h + 0x52) = k == 0 ? (u8)(-(int)(rnd() % 3)) : k == 1 ? 4 + rnd() % 3 : rnd() % 4;   /* channel count */
        M8(h + 0x53) = rnd() % 2 ? M8(h + 0x52) : rnd() % 4;
        M32(h + 0x30) = rnd() % 4; M32(h + 0x34) = rnd() % 2 ? M32(h + 0x30) : rnd() % 4;
        M32(h + 0x38) = rnd() % 0x100; M32(h + 0x3C) = rnd() % 2 ? M32(h + 0x38) : rnd() % 0x100;
        M32(h + 0x5C) = rnd() % 4; M32(h + 0x60) = rnd() % 2 ? M32(h + 0x5C) : rnd() % 4;
    }
    if (rnd() % 3 == 0)   /* storm: every handle in use, most fields changed, so the count crosses 0x7F / 0x80 at
                             varying checks */
        for (u32 j = 0; j < 16; j++) {
            const u32 h = BFH + 0x64 * j;
            M8(h) = 1;
            if (rnd() % 8) M8(h + 0x5A) = M8(h + 0x5B) + 1;
            if (rnd() % 8) M8(h + 0x55) = M8(h + 0x54) + 1;
            if (rnd() % 8) M8(h + 0x57) = M8(h + 0x56) + 1;
            if (rnd() % 8) M8(h + 0x53) = M8(h + 0x52) + 1;
            if (rnd() % 8) M32(h + 0x34) = M32(h + 0x30) + 1;
            if (rnd() % 8) M32(h + 0x3C) = M32(h + 0x38) + 1;
            if (rnd() % 8) M32(h + 0x60) = M32(h + 0x5C) + 1;
        }
    /* 6C4380 streams and SJs */
    for (u32 s = 0; s < 32; s++) { M8(STR + 20 * s) = rnd() % 3 == 0; M32(STR + 20 * s + 4) = SJS + 0x40 * (rnd() % 4); }
    for (u32 j = 0; j < 4; j++) M32(SJS + 0x40 * j) = VT;
    M32(VT + 0x18) = FN_GC;
    /* 6C3450 SJ: lists of nodes, free list, callback */
    M8(SJO + 4) = rnd() % 8 ? 1 : 0; M8(SJO + 5) = rnd() % 3 ? 1 : rnd() % 3;
    for (u32 l = 0; l < 4; l++) M32(SJO + 0x18 + 4 * l) = rnd() % 4 ? NODE + 16 * (rnd() % 8) : 0;
    M32(SJO + 0x28) = rnd() % 3 ? FN_E : 0;
    for (u32 n = 0; n < 8; n++) M32(NODE + 16 * n + 12) = rnd() % 3 ? rnd() % 0x400 : rnd();
    /* native SJ lock installed: both nests -1 .. 1, streams 0-4, drained SJs with lists of their own */
    const u32 kn = rnd() % 8;
    g_nat = kn < 4;
    M32(0x008BC8C0u) = g_nat || kn == 4 ? (u32)(uintptr_t)&dc_cri_adxps2_lock : 0x00A40000u;
    M32(0x008BC8C8u) = g_nat || kn == 5 ? (u32)(uintptr_t)&dc_cri_adxps2_unlock : 0x00A40100u;
    M32(NEST) = rnd() % 4 ? 0 : rnd() % 3 - 1; M32(SJN) = rnd() % 4 ? 0 : rnd() % 3 - 1;
    M32(VT2 + 0x18) = (u32)(uintptr_t)&func_006C3450;
    for (u32 s = 0; s < 32; s++) M32(STR + 20 * s + 0xC) = rnd() % 16 ? rnd() % 4 : rnd() % 6;
    for (u32 j = 0; j < 4; j++) {
        const u32 q = SJS + 0x40 * j;
        if (rnd() % 4) M32(q) = VT2;
        M8(q + 4) = rnd() % 16 ? 1 : 0; M8(q + 5) = rnd() % 2;
        for (u32 l = 0; l < 4; l++) M32(q + 0x18 + 4 * l) = rnd() % 3 ? rnd() % 16 ? SN + 16 * (rnd() % 32) : SN + 0x202 : 0;
        M32(q + 0x28) = rnd() % 2 ? FN_E : 0;
        M32(q + 0x14) = rnd() % 2 ? SN + 16 * (rnd() % 32) : 0;
    }
    for (u32 n = 0; n < 32; n++) {
        M32(SN + 16 * n) = rnd() % 4 ? SN + 16 * (rnd() % 32) : 0;
        if (rnd() % 8 == 0) M32(SN + 16 * n + 12) = 0;
    }
    M32(SN + 0x202) = rnd() % 2 ? SN + 16 * (rnd() % 32) : 0;   /* a node off its word alignment */
    /* 6B8F98 handles */
    for (u32 j = 0; j < 2; j++) {
        const u32 h = DTX + 0x44 * j;
        M8(h) = 1; M8(h + 1) = rnd() % 8 ? rnd() % 2 : rnd(); M8(h + 2) = rnd() % 8 ? 1 : rnd() % 3;
        M32(h + 8) = rnd() % 8 - 3;
        M32(h + 0xC) = 0x20000000u * (rnd() % 2) + DBUF + 0x100 * (rnd() % 4);
        M32(h + 0x14) = DBUF + 0x100 * (rnd() % 4) + 0xC0;
        M32(h + 0x20) = FN_R; M32(h + 0x28) = FN_S;
    }
    for (u32 b = 0; b < 4; b++) M32(DBUF + 0x100 * b + 0xC0 + 0x3C) = rnd() % 8 - 3;
    M32(0x0079063Cu) = rnd() % 8 ? 1 : rnd() % 3; M32(0x0077BF78u) = rnd() % 2; dc_ps2k_pending = rnd() % 2;
    /* 6C5078 tables */
    for (u32 t = 0; t < 24; t++) M32(SRVT + 12 * t) = rnd() % 3 ? FN_CB + 0x10 * (rnd() % 3) : 0;
    for (u32 s = 0; s < 4; s++) M32(SRVF + 4 * s) = 0;
}
int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0)
        != (void *)(uintptr_t)WLO) { printf("test_cridtr: cannot map the PS2 window\n"); return 2; }
    if ((uintptr_t)nat_stack >> 32) { printf("test_cridtr: native stack above 4 GiB\n"); return 2; }
    for (u32 seed = 1; seed <= 250000; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull + 5;
        fill();
        run(seed % 5, seed);
    }
    printf("test_cridtr: 6BF8B8 %ld scans, 6C4380 %ld drains (%ld calls), 6C3450 %ld GetChunk (%ld calls), 6C5078 %ld "
           "servers (%ld calls), 6B8F98 %ld exchanges (%ld calls); %ld drains with the native lock; %s (%ld mismatches%s)\n", cases[0], cases[1], calls[1], cases[2], calls[2], cases[3],
           calls[3], cases[4], calls[4], natd, fails || lost ? "FAIL" : "PASS", fails, lost ? ", call log overflow" : "");
    return fails != 0 || lost;
}
