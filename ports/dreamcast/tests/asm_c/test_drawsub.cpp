/* Host part of tests/asm_c/test_drawsub.sh: src/platform/dc_drawsub.c against the translated originals (bin2asm +
 * mips2c of SLUS_218.46; the VU0 helpers and Matrix4_Multiply from their matched decomp asm). PS2 window
 * 0x00700000-0x01100000 mapped at its own address; the NN globals (gp 0x00877F70) live in it.
 * Helpers: random matrices / vectors (signed zeros, Inf, +-max, huge and denormal values among them; no NaN inputs, whose
 * payload when two meet depends on the host compiler's operand order, not on the code), random VU0 files, aligned and misaligned pointers, the quaternion at any byte offset; 51CD20 / 51CD90 /
 * 51CD00 with counts at, below and above the capacity (high bit set too) and a null or given source.
 * func_0051D6D0: random node forests (1-24 nodes; child / sibling indices; flag mixes of 8, 0x1000, 0x4000, 0x8000,
 * 0x40000-0x100000; palette slots or -1), stacks near capacity, callback object / argument on or off. The callees not
 * inlined by the native (0051DE70, 0051E0E0, 00518AB0, 0051A470, 00516C70, 005165D0) are stubs that log their
 * arguments and a hash of the 64 bytes at the matrix argument, then change
 * matrices, the callback globals and VU0 registers (node flags too: flag 0x4000 only from 51DE70 / 51E0E0; the other
 * four store no node flag) from a per-pass generator (the same sequence when the calls match). vf0 = {0,0,0,1} in the walks.
 * Compared: memory (the heap region and the globals page), the call logs, v0 where defined. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32; typedef int16_t s16;
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M16(a) (*(volatile s16 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define GLO 0x00872000u   /* globals page compared: 0x872000-0x874000 */
#define GSZ 0x2000u
#define HEAP 0x00900000u
#define HSZ 0x0000A000u   /* every region below lies in it */
#define NODES (HEAP + 0x00000u)
#define TRS   (HEAP + 0x03800u)
#define STK   (HEAP + 0x04A00u)   /* stack object */
#define SBUF  (HEAP + 0x04B00u)   /* stack buffer: up to 64 entries */
#define PAL   (HEAP + 0x05C00u)
#define BB    (HEAP + 0x07400u)
#define SCR   (HEAP + 0x07800u)   /* helper scratch */
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
u32 dc_nncull_pic;
static u32 pose_asked;
void dc_pose_read(u32 p) { pose_asked = p; }   /* what it does: test_poselazy.sh */
u32 func_0051D960(u32, u32, u32, u32, u32, u32, u32); u32 __wrap_func_0051D960(u32, u32, u32, u32, u32, u32, u32);
u32 func_0051D6D0(u32); u32 __wrap_func_0051D6D0(u32);
u32 func_005182E0(u32, u32); u32 __wrap_func_005182E0(u32, u32);
u32 func_005188A0(u32, u32, f32, f32, f32); u32 __wrap_func_005188A0(u32, u32, f32, f32, f32);
u32 func_00518850(u32, u32, f32, f32, f32); u32 __wrap_func_00518850(u32, u32, f32, f32, f32);
/* the translation's full signature (no argmask masks here): a3 / t0-t3 get poison, so a read of an old register (the
 * ldl / ldr pair loads t0 / t1) is a deterministic mismatch, not whatever the host left in those argument registers */
u32 func_00518590(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32); u32 __wrap_func_00518590(u32, u32, u32);
u32 func_00527500(u32, u32, u32, u32); u32 __wrap_func_00527500(u32, u32, u32, u32);
u32 func_00518B00(u32); u32 __wrap_func_00518B00(u32); u32 func_005189D0(u32, u32, u32); u32 __wrap_func_005189D0(int, u32, u32);
u32 func_00518650(u32, u32, u32); u32 __wrap_func_00518650(u32, u32, int); u32 func_005186D0(u32, u32, u32); u32 __wrap_func_005186D0(u32, u32, int);
u32 func_00518450(u32, u32); u32 __wrap_func_00518450(u32, u32); u32 func_00518310(u32, u32); u32 func_005364D0(u32, u32, u32); u32 __wrap_func_00518310(u32, u32);
u32 func_00518750(u32, u32, u32); u32 __wrap_func_00518750(u32, u32, int);
u32 func_0051CD00(u32); u32 __wrap_func_0051CD00(u32);
u32 func_0051CD20(u32, u32); u32 __wrap_func_0051CD20(u32, u32);
u32 func_0051CD90(u32); u32 __wrap_func_0051CD90(u32);
u32 Matrix4_Multiply(u32, u32, u32);   /* the decomp source's name; the bin2asm units call func_005184C0 */
u32 func_005184C0(u32 a, u32 b, u32 c) { return Matrix4_Multiply(a, b, c); }
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 fbits(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }
static int tame;   /* no infinities, so no NaN from the products */
static f32 rflt(void) {
    switch (tame ? 9 : rnd() % 40) {
    case 0: return 0.0f;
    case 1: return -0.0f;
    case 2: return fbits(0x7F7FFFFFu | ((rnd() & 1) << 31));       /* +-max (no NaN inputs: their payload order is the compiler's) */
    case 3: return fbits(0x7F800000u | ((rnd() & 1) << 31));
    case 4: return fbits((rnd() & 0x807FFFFFu));                   /* denormal */
    case 5: return fbits(0x7E000000u | (rnd() & 0x80FFFFFFu));      /* huge */
    default: return ((f32)(int)(rnd() % 20001) - 10000.0f) / (f32)(1 + rnd() % 997);
    }
}
static void rmem(u32 a, u32 n) { for (u32 k = 0; k < n; k += 4) MF(a + k) = rflt(); }
static void rvu(void) {
    for (int k = 0; k < 32; k++) for (int l = 0; l < 4; l++) dc_vu0_vf[k][l] = rflt();
    dc_vu0_vf[0][0] = dc_vu0_vf[0][1] = dc_vu0_vf[0][2] = 0.0f; dc_vu0_vf[0][3] = 1.0f;   /* the hardware's constant */
    for (int l = 0; l < 4; l++) dc_vu0_acc[l] = rflt();
}
static u32 fnv(const void *p, u32 n, u32 h = 2166136261u) { const u8 *b = (const u8 *)p; while (n--) h = (h ^ *b++) * 16777619u; return h; }

/* ---- state snapshots ---- */
struct St { u8 heap[HSZ], glob[GSZ]; f32 vf[32][4], acc[4]; };
static St s0, s1, sref;
static void save(St &s) {
    memcpy(s.heap, (void *)(uintptr_t)HEAP, HSZ); memcpy(s.glob, (void *)(uintptr_t)GLO, GSZ);
    memcpy(s.vf, dc_vu0_vf, sizeof s.vf); memcpy(s.acc, dc_vu0_acc, 16);
}
static void load(const St &s) {
    memcpy((void *)(uintptr_t)HEAP, s.heap, HSZ); memcpy((void *)(uintptr_t)GLO, s.glob, GSZ);
    memcpy(dc_vu0_vf, s.vf, sizeof s.vf); memcpy(dc_vu0_acc, s.acc, 16);
}
static int differ(const St &a, const St &b) {
    return memcmp(a.heap, b.heap, HSZ) ? 1 : memcmp(a.glob, b.glob, GSZ) ? 2 : 0;
}

/* ---- recording / perturbing stubs ---- */
#define LOGN 4096
static u32 lg[2][LOGN][8], nlg[2], pass_;
static u64 ps;   /* perturbation generator, reset per pass */
static u32 prnd(void) { ps ^= ps << 13; ps ^= ps >> 7; ps ^= ps << 17; return (u32)(ps >> 16); }
static u32 nnodes, gcb = 0x00873C74u, garg = 0x00873C78u, gsc = 0x00872880u;   /* callback object, argument, scale of the walk under test */
static void logc(u32 id, u32 a, u32 b, u32 c, u32 d, u32 e, u32 mat) {
    if (nlg[pass_] >= LOGN) return;
    u32 *L = lg[pass_][nlg[pass_]++];
    L[0] = id; L[1] = a; L[2] = b; L[3] = c; L[4] = d; L[5] = e;
    L[6] = 0; L[7] = mat ? fnv((void *)(uintptr_t)(mat & ~15u), 64) : 0;
}
static void perturb(u32 mat, u32 deleg = 0x4000u) {   /* deleg: node flags of the delegated kind only from the two delegated walks */
    const u32 r = prnd();
    if (r & 1) for (int k = 0; k < 3; k++) { int v = 1 + prnd() % 31; for (int l = 0; l < 4; l++) dc_vu0_vf[v][l] = fbits(prnd() & 0xBFFFFFFFu); }
    if (r & 2) dc_vu0_acc[prnd() % 4] = fbits(prnd() & 0xBFFFFFFFu);
    if ((r & 4) && mat) MF((mat & ~15u) + 4 * (prnd() % 16)) = fbits(0x3F800000u + (prnd() & 0xFFFF));
    if ((r & 8) && nnodes) M32(M32(0x00873C7Cu) + 0x90 * (prnd() % nnodes)) ^= (prnd() % 3 == 0 ? deleg : 0) | 0x80000u | 0x100000u | 8u | 0x1000u;
    if (r & 16) M32(gcb) = M32(gcb) ? 0 : 0x00C0B000u;
    if (r & 32) M32(garg) = prnd() & 1 ? 0 : 0x00CA0000u;
    if (r & 64) MF(gsc) = fbits(prnd() & 0xBFFFFFFFu);
}
/* kept poses: callees with fixed results of what the real ones read, no log (0x5165D0 leaves before it uses the scale when its options are 0) */
static int calm; static long ncalm[2], ndeleg;
static void cmat(u32 a0, u32 k) { a0 &= ~15u; const u32 h = fnv((void *)(uintptr_t)a0, 64) + k; MF(a0 + 4 * (h % 11)) = fbits(0x3F800000u + (h >> 12)); }
extern "C" {
/* a matrix in a frame of the original: its address depends on the depth of the calls (one frame a node there, a loop here); its contents are logged */
static u32 onstack(u32 a) { const u32 b = (u32)(uintptr_t)h_stack; return a - b < sizeof h_stack ? 0x57AC0000u | (a & 15) : a; }
u32 func_0051DE70(u32 a0) { if (calm) { M32(PAL + 0x7C0) += 3; ndeleg++; return 0; } logc(1, a0, 0, 0, 0, 0, M32(M32(0x00873C84u) + 0xC)); perturb(M32(M32(0x00873C84u) + 0xC)); return 0x11; }
u32 func_0051E0E0(u32 a0) { if (calm) { M32(PAL + 0x7C0) += 5; ndeleg++; return 0; } logc(2, a0, 0, 0, 0, 0, M32(M32(0x00873C84u) + 0xC)); perturb(M32(M32(0x00873C84u) + 0xC)); return 0x12; }
u32 func_00518AB0(u32 a0, u32 a1) { if (calm) { cmat(a0, fnv((void *)(uintptr_t)a1, 48)); return 0; } logc(3, onstack(a0), a1, 0, 0, 0, a0); perturb(a0, 0); return 0x13; }
u32 func_0051A470(u32 a0, u32 a1) { if (calm) { cmat(a0, a1); return 0; } logc(4, onstack(a0), a1, 0, 0, 0, a0); perturb(a0, 0); return 0x14; }
f32 func_00516C70(u32 a0) { if (calm) return fbits(0x3F000000u + (fnv((void *)(uintptr_t)a0, 64) & 0xFFFFF)); logc(5, a0, 0, 0, 0, 0, a0); perturb(a0, 0); return fbits(0x3F000000u + (prnd() & 0xFFFFF)); }
u32 func_005165D0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, f32 f12) {
    u32 fb; memcpy(&fb, &f12, 4);
    if (calm) {
        ncalm[pass_]++; M32(0x00873C10u) = a0; M32(0x00873C14u) = a1;
        const u32 w = M32(a0 + 4 * a2);
        if (!(w & 0x401)) M32(a0 + 4 * a2) = w | (fnv((void *)0x0089C0A0u, 64, fnv((void *)0x0089C790u, 8, fnv((void *)(uintptr_t)a3, 64, M32(a1 + 0x90 * a2) + t0 * 7 + (t0 ? fb : 0)))) + M32(0x00873CD0u) * 0x100) << 1;
        return 0;
    }
    logc(6, a0, a1, a2, a3, t0 ^ fb * 31u, a3); perturb(a3, 0); return 0x16;
}
/* what 0x527500 calls for a bent arm or leg: matrices on its stack, so no addresses in the log */
static void fill(u32 a, u32 n) { for (u32 k = 0; k < n; k += 4) MF((a & ~15u) + k) = (f32)(int)(prnd() % 2001) / 1000.0f - 1.0f; }
u32 func_00520C30(u32 a0) { logc(7, 1, 0, 0, 0, 0, 0); fill(a0, 64); return 0; }
u32 func_005182D0(u32 a0, u32 a1) { logc(7, 2, 0, 0, 0, 0, a1); fill(a0, 16); return 0; }
u32 func_00518230(u32 a0, u32 a1, u32 a2) { logc(7, 3, a1, 0, 0, 0, 0); fill(a0, 16); return 0; }
u32 func_00518910(u32 a0, u32 a1) { logc(7, 4, 0, 0, 0, 0, 0); fill(a0, 64); return 0; }
u32 func_005294F0(u32 a0, u32 a1, u32 a2, f32 f12) { u32 b; memcpy(&b, &f12, 4); logc(7, 5, b, 0, 0, 0, a1); fill(a0, 64); fill(a2, 64); return 0; }
u32 func_00529650(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, f32 f12, f32 f13) {
    u32 b, c; memcpy(&b, &f12, 4); memcpy(&c, &f13, 4); logc(7, 6, b, c, t1, 0, a1); fill(a0, 64); fill(a2, 64); fill(a3, 64); fill(t0, 64); return 0; }
}

static long fails, cases;
static void report(const char *what, u32 seed, int d, u32 r0, u32 r1) {
    if (fails < 4 && d == 1)
        for (u32 k = 0; k < HSZ; k += 4)
            if (memcmp(sref.heap + k, s1.heap + k, 4)) {
                u32 a, b; memcpy(&a, sref.heap + k, 4); memcpy(&b, s1.heap + k, 4);
                printf("  first heap difference at %08x: %08x / %08x\n", HEAP + k, a, b); break;
            }
    if (fails++ < 12) printf("test_drawsub: %s MISMATCH seed %u: state %d (1 heap 2 globals), v0 %08x / %08x, calls %u / %u\n",
                             what, seed, d, r0, r1, nlg[0], nlg[1]);
}

/* ---- helpers ---- */
static void test_helpers(void) {
    for (u32 seed = 1; seed <= 60000; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull + 7;
        rmem(SCR, 0x400); rvu();
        for (u32 k = 0x300; k < 0x360; k++) *(volatile u8 *)(uintptr_t)(SCR + k) = rnd() & 0xBF;   /* any 4-byte window: no NaN */
        const u32 which = seed % 14; const int ang = rnd() % 3 ? (int)(rnd() % 0x20000) - 0x10000 : (int)rnd() * (int)(rnd() % 2);
        const u32 d = SCR + 0x40 * (rnd() % 8) + (rnd() % 4 == 0 ? 4 * (rnd() % 4) : 0);
        const u32 s = rnd() % 5 == 0 ? d : SCR + 0x200 + 0x40 * (rnd() % 4) + (rnd() % 4 == 0 ? 4 * (rnd() % 4) : 0);
        const u32 q = SCR + 0x300 + rnd() % 64;
        if (which == 12) {   /* inverses: ordinary numbers, some rows alike, zero or tiny */
            for (u32 k = 0; k < 16; k++) MF((s & ~15u) + 4 * k) = ((f32)(int)(rnd() % 20001) - 10000.0f) / 1000.0f;
            const u32 z = rnd() % 6, row = 16 * (rnd() % 3);
            if (z < 3) for (u32 k = 0; k < 12; k += 4) MF((s & ~15u) + row + k) = z == 0 ? 0.0f : z == 1 ? MF((s & ~15u) + k) : fbits(0x00800000u + (rnd() & 0x3FFFFFu));
        }
        const f32 x = rflt(), y = rflt(), z = rflt();
        u32 st = STK, cap = rnd() % 4 == 0 ? (rnd() | 0x80000000u) : rnd() % 8, cnt = rnd() % 3 == 0 ? (rnd() | 0x80000000u) : rnd() % 9;
        M32(st) = cap; M32(st + 4) = cnt; M32(st + 8) = rnd(); M32(st + 0xC) = SBUF + 0x40 * (rnd() % 8) + (rnd() % 4 == 0 ? 8 : 0);
        const u32 src = rnd() % 2 ? 0 : SCR + 0x40 * (rnd() % 8);
        const u32 pz = rnd() | 0x80808080u;   /* poison of the unread argument registers (func_00518590) */
        save(s0);
        u32 r[2];
        for (int p = 0; p < 2; p++) {
            load(s0); h_sp = 0;
            switch (which) {
            case 0: r[p] = (p ? __wrap_func_005182E0 : func_005182E0)(d, s); break;
            case 1: r[p] = (p ? __wrap_func_005188A0 : func_005188A0)(d, s, x, y, z); break;
            case 2: r[p] = (p ? __wrap_func_00518850 : func_00518850)(d, s, x, y, z); break;
            case 3: r[p] = p ? __wrap_func_00518590(d, s, q) : func_00518590(d, s, q, pz, pz, ~pz, pz ^ 0x5A5A5A5Au, ~pz, 0, 0, 0, 0, 0, 0, 0, 0); break;
            case 4: r[p] = (p ? __wrap_func_0051CD00 : func_0051CD00)(st); break;
            case 5: (p ? __wrap_func_0051CD20 : func_0051CD20)(st, src); r[p] = 0; break;
            case 7: (p ? __wrap_func_005189D0 : (u32 (*)(int, u32, u32))func_005189D0)(ang, SCR + 0x40, SCR + 0x44 + 4 * (rnd() * 0)); r[p] = 0; break;
            case 9: (p ? __wrap_func_00518650 : (u32 (*)(u32, u32, int))func_00518650)(d, s, ang); r[p] = 0; break;
            case 10: (p ? __wrap_func_005186D0 : (u32 (*)(u32, u32, int))func_005186D0)(d, s, ang); r[p] = 0; break;
            case 11: (p ? __wrap_func_00518450 : func_00518450)(d, s); r[p] = 0; break;
            case 12: r[p] = (p ? __wrap_func_00518310 : func_00518310)(d, s); break;
            case 13: if (p) for (int l = 0; l < 4; l++) dc_vu0_vf[10][l] = x + (f32)l;   /* the original twice: its result does not depend on what it finds in vf10 */
                     func_005364D0(d & ~15u, s & ~15u, SCR + 0x40 * (seed / 14 % 8)); r[p] = 0; break;
            case 8: (p ? __wrap_func_00518750 : (u32 (*)(u32, u32, int))func_00518750)(d, s, ang); r[p] = 0; break;
            default: (p ? __wrap_func_0051CD90 : func_0051CD90)(st); r[p] = 0; break;
            }
            save(p ? s1 : sref);
        }
        cases++;
        const int dd = differ(sref, s1);
        static const char *nm[14] = { "005182E0", "005188A0", "00518850", "00518590", "0051CD00", "0051CD20", "0051CD90", "005189D0", "00518750", "00518650", "005186D0", "00518450", "00518310", "005364D0 (vf10)" };
        if (dd || r[0] != r[1]) report(nm[which], seed, dd, r[0], r[1]);
        if (getenv("DS_DBG") && (u32)atoi(getenv("DS_DBG")) == seed) {
            printf("dbg seed %u which %u d %08x s %08x q %08x\n", seed, which, d, s, q);
            for (int k = 0; k < 16; k++) { u32 a, b, c; memcpy(&a, s0.heap + (d & ~15u) - HEAP + 4 * k, 4); memcpy(&b, sref.heap + (d & ~15u) - HEAP + 4 * k, 4); memcpy(&c, s1.heap + (d & ~15u) - HEAP + 4 * k, 4); printf("  d[%d] in %08x ref %08x nat %08x\n", k, a, b, c); }
            for (int k = 0; k < 16; k++) { u32 a; memcpy(&a, s0.heap + (s & ~15u) - HEAP + 4 * k, 4); printf("  s[%d] %08x\n", k, a); }
        }
    }
}

/* ---- the node walk ---- */
static u32 tmax = 24, tslot = 32;   /* the kept poses are tested with up to 96 nodes too */
static void build_tree(void) {
    const u32 n = 1 + rnd() % tmax; nnodes = n;
    rmem(NODES, 0x90 * tmax); rmem(TRS, 0x30 * tmax);
    int parent[96], first[96], last[96];
    for (u32 k = 0; k < n; k++) { first[k] = last[k] = -1; parent[k] = k ? (int)(rnd() % k) : -1; }
    int top_last = 0;
    for (u32 k = 0; k < n; k++) { M16(NODES + 0x90 * k + 8) = -1; M16(NODES + 0x90 * k + 0xA) = -1; }
    for (u32 k = 1; k < n; k++) {
        if (rnd() % 6 == 0) { M16(NODES + 0x90 * top_last + 0xA) = (s16)k; top_last = (int)k; continue; }   /* root sibling */
        const int p = parent[k];
        if (first[p] < 0) { first[p] = (int)k; M16(NODES + 0x90 * p + 8) = (s16)k; }
        else M16(NODES + 0x90 * last[p] + 0xA) = (s16)k;
        last[p] = (int)k;
    }
    for (u32 k = 0; k < n; k++) {
        u32 f = rnd() & 0x00E01007u & ~0x1000u;
        if (rnd() % 4 == 0) f |= 0x1000;
        if (rnd() % 3 == 0) f |= 0x40000u << (rnd() % 3);
        if (rnd() % 3 == 0) f |= 8;
        if (rnd() % 20 == 0) f |= 0x4000;
        if (rnd() % 20 == 0) f |= 0x8000;
        M32(NODES + 0x90 * k) = f;
        M16(NODES + 0x90 * k + 4) = rnd() % 3 == 0 ? -1 : (s16)(rnd() % tslot);
    }
}
static long ncall[8], npush;
static void test_walk(const int nb) {   /* nb: func_00518B00, objects without motion */
    if (nb) { gcb = 0x00873C34u; garg = 0x00873C38u; gsc = 0x0087287Cu; }
    for (u32 seed = 1; seed <= 20000; seed++) {
        rs = seed * 0xD1B54A32D192ED03ull + 3;
        memset((void *)(uintptr_t)HEAP, 0, HSZ);
        build_tree();
        rmem(SBUF, 0x40 * 66); rmem(PAL, 0x40 * 32); rmem(BB, 0x40);
        const u32 cnt = rnd() % 8;
        M32(STK) = rnd() % 4 == 0 ? cnt + rnd() % 6 : 64; M32(STK + 4) = cnt; M32(STK + 8) = rnd(); M32(STK + 0xC) = SBUF + 0x40 * cnt;
        M32(0x00873C7Cu) = NODES; M32(0x00873C80u) = TRS; M32(0x00873C84u) = STK; M32(0x00873C60u) = BB;
        M32(0x00873C70u) = PAL + (rnd() % 4 == 0 ? 4 : 0);
        M32(0x00873C74u) = rnd() % 2 ? 0x00C0B000u : 0; M32(0x00873C78u) = rnd() % 2 ? 0x00CA0000u : 0;
        MF(0x00872880u) = rflt();
        if (nb) {
            for (u32 k = 0; k < nnodes; k++) {
                u32 f = M32(NODES + 0x90 * k) & ~0xF07u; if (rnd() % 4 == 0) f |= 1; if (rnd() % 4 == 0) f |= 2; if (rnd() % 3 == 0) f |= 4;
                if (rnd() % 5 == 0) f |= 0x2000;
                M32(NODES + 0x90 * k) = f | (rnd() % 8 ? (const u32[]){ 0, 0x100, 0x400 }[rnd() % 3] : rnd() & 0xF00);
                for (u32 l = 0; l < 3; l++) M32(NODES + 0x90 * k + 0x18 + 4 * l) = rnd() % 4 == 0 ? 0 : rnd() % 2 ? rnd() % 0x10000 : rnd() * 3u;
            }
            M32(0x00873C3Cu) = NODES; M32(0x00873C40u) = STK; M32(0x00873C20u) = BB; M32(0x00873C30u) = M32(0x00873C70u);
            M32(gcb) = M32(0x00873C74u); M32(garg) = M32(0x00873C78u); MF(gsc) = rflt();
        }
        rvu();
        dc_vu0_vf[0][0] = dc_vu0_vf[0][1] = dc_vu0_vf[0][2] = 0.0f; dc_vu0_vf[0][3] = 1.0f;   /* the hardware's constant */
        const u32 root = rnd() % 5 == 0 ? rnd() % nnodes : 0;
        save(s0);
        u32 rv[2];
        for (int p = 0; p < 2; p++) {
            load(s0); h_sp = 0; pass_ = p; nlg[p] = 0; ps = seed * 0x2545F4914F6CDD1Dull + 1;
            rv[p] = nb ? (p ? __wrap_func_00518B00 : func_00518B00)(root) : (p ? __wrap_func_0051D6D0 : func_0051D6D0)(root);
            save(p ? s1 : sref);
        }
        cases++;
        for (u32 k = 0; k < nlg[0]; k++) ncall[lg[0][k][0] % 8]++;
        npush += M32(STK + 4) != cnt;
        const int dd = differ(sref, s1);
        const int dl = nlg[0] != nlg[1] || memcmp(lg[0], lg[1], sizeof lg[0][0] * nlg[0]);
        if (dd || dl) { report(nb ? dl ? "00518B00 calls" : "00518B00" : dl ? "0051D6D0 calls" : "0051D6D0", seed, dd, rv[0], rv[1]); }
    }
}
/* func_0051D960 several times into the same palette over three pictures: between two calls nothing, or one of the things a pose reads or has
 * written, is changed; every state after a call is compared (without the stack above its top) */
static u32 fnvw(const void *p, u32 n, u32 h) { const u32 *w = (const u32 *)p; for (n /= 4; n--; w++) { h = (h ^ *w) * 16777619u; h ^= h >> 15; } return h; }
static void test_kept(void) {
    const u32 N = getenv("KEPT") ? atoi(getenv("KEPT")) : 8000;
    static u32 sum[2][16]; long kept = 0, all = 0, nbig = 0, kbig = 0;
    const u32 OBJ = SCR + 0x200, ST = SCR + 0x240;
    calm = 1; pass_ = 0; tame = 1; rvu();
    for (u32 seed = 1; seed <= N; seed++) {
        rs = seed * 0xA0761D6478BD642Full + 5;
        memset((void *)(uintptr_t)HEAP, 0, HSZ);
        tmax = seed % 3 ? 24 : 96; tslot = seed % 3 ? 32 : 96;
        build_tree(); nbig += nnodes > 48;
        for (u32 k = 0; k < nnodes; k++) if (seed % 8) M32(NODES + 0x90 * k) &= ~0xC000u;
        rmem(PAL, 0x40 * tslot); rmem(BB, 0x40); rmem(0x0089C0A0u, 64); rmem(0x0089C790u, 8); M32(0x00873CD0u) = rnd() % 2;
        M32(STK) = 64; M32(STK + 4) = 0; M32(STK + 0xC) = SBUF; M32(OBJ + 0x28) = nnodes; M32(OBJ + 0x30) = NODES;
        const u32 base = rnd() % 8 ? BB : 0, st = rnd() % 8 ? ST : 0; u32 opts = rnd() % 4 ? 1 + rnd() % 3 : 0;
        const u64 seq = rs; const u32 opt0 = opts;
        save(s0); u8 view[80]; memcpy(view, (void *)0x0089C0A0u, 64); memcpy(view + 64, (void *)0x0089C790u, 8);
        for (int p = 0; p < 2; p++) {
            load(s0); for (int k = 0; k < 16; k++) M32(0x00816B60u + 4 * k) = k % 5 ? 0 : 0x3F800000u;
            memcpy((void *)0x0089C0A0u, view, 64); memcpy((void *)0x0089C790u, view + 64, 8); rs = seq; pass_ = p; opts = opt0; dc_nncull_pic += 7;
            u32 init = 0;
            for (int c = 0; c < 12; c++) {
                if (c % 4 == 0) dc_nncull_pic++;
                h_sp = 0;
                for (u32 k = 0x00873C60u; k < 0x00873C88u; k += 4) M32(k) = rnd();   /* another object's walk */
                M32(0x00872880u) = rnd(); M32(0x00873C10u) = rnd(); M32(0x00873C14u) = rnd(); rmem(SBUF, 64);
                const u32 k = rnd() % nnodes;
                if (c) switch (rnd() % 20) {
                case 0: M32(TRS + 0x30 * k + 4 * (rnd() % 3)) ^= rnd() % 2 ? 0x80000000u : 1u << (rnd() % 23); break;
                case 1: M32(TRS + 0x30 * k + 0x10 + 4 * (rnd() % 4)) ^= rnd() % 2 ? 0x80000000u : 1u << (rnd() % 23); break;
                case 2: M32((base ? BB : 0x00816B60u) + 4 * (rnd() % 12)) ^= 0x00100000u; break;
                case 3: init ^= 0x400u; break;
                case 4: M32(0x0089C0A0u + 4 * (rnd() % 16)) ^= 1u << (rnd() % 32); break;
                case 5: M32(0x0089C790u + 4 * (rnd() % 2)) ^= 1u << (rnd() % 32); break;
                case 6: M32(0x00873CD0u) ^= 1; break;
                case 7: M32(NODES + 0x90 * k) ^= 8; break;
                case 8: if (M16(NODES + 0x90 * k + 4) >= 0) M32(PAL + 0x40 * M16(NODES + 0x90 * k + 4) + 4 * (rnd() % 16)) ^= 1u << (rnd() % 32); break;
                case 9: opts = opts ? opts + 1 : 1; break;
                }
                if (st) for (u32 i = 0; i < nnodes; i++) M32(st + 4 * i) = i % 3 ? 0 : init;
                const long before = ncalm[p];
                (p ? __wrap_func_0051D960 : func_0051D960)(PAL, st, OBJ, TRS, base, STK, opts);
                if (p && st) { all++; kept += ncalm[1] == before; kbig += nnodes > 48 && ncalm[1] == before; }
                memset((void *)(uintptr_t)(SBUF + 64), 0, 0x40 * 65);
                save(s1); sum[p][c] = fnvw(s1.glob, GSZ, fnvw(s1.heap, HSZ, 2166136261u));
            }
        }
        cases++;
        for (int c = 0; c < 12; c++) if (sum[0][c] != sum[1][c]) { if (fails++ < 12) printf("test_drawsub: 0051D960 MISMATCH seed %u call %d\n", seed, c); break; }
    }
    tmax = 24; tslot = 32;
    printf("test_drawsub: 0051D960: %ld calls with status words, %ld kept (%ld of more than 48 nodes, %ld such trees), %ld delegated subtrees\n", all, kept, kbig, nbig, ndeleg);
    if (kept < all / 4 || kbig < nbig || !ndeleg) { printf("test_drawsub: too few kept poses\n"); fails++; }
    calm = 0; tame = 0;
}
/* func_00527500: the matrix of one node (parent +6); bent arms and legs only in a plain chain: 0x4000 0x2000, or 0x8000 0x10000 0x2000 from the top */
static long nbent;
static void test_one(void) {
    gcb = 0x00873C74u; garg = 0x00873C78u; gsc = 0x00872880u;
    for (u32 seed = 1; seed <= 40000; seed++) {
        rs = seed * 0xA0761D6478BD642Full + 5;
        memset((void *)(uintptr_t)HEAP, 0, HSZ);
        const u32 n = 1 + rnd() % 24, chain = rnd() % 2; nnodes = n;
        rmem(NODES, 0x90 * 24); rmem(TRS, 0x30 * 24); rmem(SCR, 0x400); rmem(BB, 0x40);
        for (u32 k = 0; k < n; k++) {
            u32 f = rnd() & 0x00E00007u;
            if (rnd() % 5 == 0) f |= 0x1000;
            if (rnd() % 5 == 0) f |= 0x40000u << (rnd() % 3);
            M32(NODES + 0x90 * k) = f;
            M16(NODES + 0x90 * k + 6) = !k ? -1 : chain ? (s16)(k - 1) : rnd() % 8 ? (s16)(rnd() % k) : -1;
            M16(NODES + 0x90 * k + 8) = k + 1 < n ? (s16)(k + 1) : -1;
        }
        if (chain && n > 4 && rnd() % 3 == 0) {
            const u32 j = 1 + rnd() % (n - 3), a = NODES + 0x90 * j; nbent++;
            if (rnd() % 2) { M32(a) |= 0x4000u; M32(a + 0x90) |= 0x2000u; }
            else { M32(a) |= 0x8000u; M32(a + 0x90) |= 0x10000u; M32(a + 0x120) |= 0x2000u; }
        }
        const u32 obj = SCR + 0x200, m = SCR + 0x80 + (rnd() % 4 == 0 ? 4 : 0), i = rnd() % 3 ? rnd() % n : n - 1;
        M32(obj + 0x30) = NODES; M32(0x00873C7Cu) = NODES;
        M32(0x00873E20u) = rnd() % 8 ? BB : (m & ~15u) + 16 * (rnd() % 7) - 48;
        rvu(); save(s0);
        for (int p = 0; p < 2; p++) {
            load(s0); h_sp = 0; pass_ = p; nlg[p] = 0; ps = seed * 0x2545F4914F6CDD1Dull + 1;
            (p ? __wrap_func_00527500 : func_00527500)(m, obj, i, TRS);
            save(p ? s1 : sref);
        }
        cases++;
        const int dd = differ(sref, s1), dl = nlg[0] != nlg[1] || memcmp(lg[0], lg[1], sizeof lg[0][0] * nlg[0]);
        if (dd || dl) report(dl ? "00527500 calls" : "00527500", seed, dd, 0, 0);
        if (pose_asked != TRS) report("00527500: the pose was not asked for", seed, 1, 0, 0);
        pose_asked = 0;
    }
}
/* node after node of one or two poses, with every input changed now and then between two of them (0x527500 keeps the last way down) */
long nm_steps;   /* counted by one build of test_drawsub.sh */
static void test_way(void) {
    long steps = 0;
    for (u32 seed = 1; seed <= 6000; seed++) {
        rs = seed * 0xD6E8FEB86659FD93ull + 9;
        memset((void *)(uintptr_t)HEAP, 0, HSZ);
        const u32 n = 2 + rnd() % 23, deep = rnd() % 2; nnodes = n;
        rmem(NODES, 0x90 * 24); rmem(TRS, 0x30 * 48); rmem(SCR, 0x400); rmem(BB, 0x80);
        /* no infinities, nothing that grows to one: which NaN comes out of two is the host compiler's choice */
        for (u32 q = 0; q < 0x30 * 48 + 0x80; q += 4) { const u32 w = q < 0x80 ? BB + q : TRS + q - 0x80; if ((M32(w) >> 23 & 255) > 0x84) MF(w) = (f32)(int)(rnd() % 20001) / 1000.0f - 10.0f; }
        for (u32 k = 0; k < n; k++) {
            M32(NODES + 0x90 * k) = (rnd() & 0x00E00007u) | (rnd() % 24 == 0 ? 0x1000u : 0) | (rnd() % 24 == 0 ? 0x40000u << (rnd() % 3) : 0);
            M16(NODES + 0x90 * k + 6) = !k ? -1 : deep || rnd() % 3 ? (s16)(k - 1) : (s16)(rnd() % k);
        }
        const u32 obj = SCR + 0x200, m = SCR + 0x80; u32 trs = TRS, i = n - 1;
        M32(obj + 0x30) = NODES; M32(0x00873C7Cu) = NODES; M32(0x00873E20u) = BB;
        for (int c = 0; c < 24; c++) {
            const u32 j = rnd() % n;
            switch (rnd() % 20) {
            case 0: M32(trs + 0x30 * j + 4 * (rnd() % 3)) ^= rnd() % 2 ? 0x80000000u : 1u << (rnd() % 23); break;
            case 1: M32(trs + 0x30 * j + 0x10 + 4 * (rnd() % 4)) ^= rnd() % 2 ? 0x80000000u : 1u << (rnd() % 23); break;
            case 2: M32(trs + 0x30 * j + 0x20 + 4 * (rnd() % 3)) ^= rnd() % 2 ? 0x80000000u : 1u << (rnd() % 23); break;
            case 3: M32(M32(0x00873E20u) + 4 * (rnd() % 16)) ^= rnd() % 2 ? 0x80000000u : 1u << (rnd() % 23); break;
            case 4: M32(0x00873E20u) ^= BB ^ (BB + 0x40); break;                       /* the other base matrix */
            case 5: trs ^= TRS ^ (TRS + 0x480); break;                                 /* the other pose */
            case 6: if (j) M16(NODES + 0x90 * j + 6) = (s16)(rnd() % j); break;        /* another parent */
            case 7: M32(NODES + 0x90 * j) ^= 0x40000u; break;
            case 8: M32(trs + 0x30 * j + (rnd() % 2 ? 0xC : 0x2C)) ^= 1; break;        /* words nobody reads */
            }
            if (rnd() % 4) i = rnd() % n;
            for (int k = (int)i; k >= 0; k = M16(NODES + 0x90 * k + 6)) steps++;
            rvu(); save(s0);
            for (int p = 0; p < 2; p++) {
                load(s0); h_sp = 0; pass_ = p; nlg[p] = 0; ps = seed * 0x2545F4914F6CDD1Dull + c;
                (p ? __wrap_func_00527500 : func_00527500)(m, obj, i, trs);
                save(p ? s1 : sref);
            }
            cases++;
            const int dd = differ(sref, s1), dl = nlg[0] != nlg[1] || memcmp(lg[0], lg[1], sizeof lg[0][0] * nlg[0]);
            if (dd || dl) report("00527500 way", seed, dd, 0, 0);
            load(sref);
        }
    }
    if (nm_steps) { printf("test_drawsub: %ld steps on the ways, %ld made\n", steps, nm_steps); if (nm_steps * 3 > steps * 2) { fails++; printf("test_drawsub: ways are not kept\n"); } }
}
int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0)
        != (void *)(uintptr_t)WLO) { printf("test_drawsub: cannot map the PS2 window\n"); return 2; }
    {   FILE *f = fopen(getenv("SINE"), "rb");
        if (!f || fread((void *)(uintptr_t)0x00768BB0u, 1, 64, f) != 64 || fread((void *)(uintptr_t)0x00816C10u, 1, 4100, f) != 4100) { printf("test_drawsub: no sine table\n"); return 2; }
        fclose(f); }
    if (getenv("WAY")) { test_way(); return fails != 0; }
    if (getenv("KEPT")) { test_kept(); return fails != 0; }
    test_helpers();
    const long hc = cases; cases = 0;
    test_walk(0); test_walk(1);
    const long wc = cases; test_one(); printf("test_drawsub: %ld single nodes, %ld trees with a bent arm or leg\n", cases - wc, nbent); cases = wc;
    test_kept(); test_way();
    printf("test_drawsub: %ld helper calls, %ld node walks (stub calls: 51DE70 %ld, 51E0E0 %ld, 518AB0 %ld, 51A470 %ld, "
           "516C70 %ld, 5165D0 %ld; %ld walks end with another stack depth), %s (%ld mismatches)\n", hc, cases, ncall[1],
           ncall[2], ncall[3], ncall[4], ncall[5], ncall[6], npush, fails ? "FAIL" : "PASS", fails);
    return fails != 0;
}
