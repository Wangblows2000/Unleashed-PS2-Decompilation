/* Host part of tests/asm_c/test_texrun.sh: the rigid mesh-set loops (dc_meshcull.c) with the real material, texture and packet builders behind them, on random
 * objects whose sets often differ from the one before in the texture only.  Prints for each case a sum over its DMA chain (at each mesh the GS registers, VU1's memory and the program
 * the chain has set, the uploads in their order) and one of the draw state's words; the script compares the output with that of the loop without its short way. */
#define _GNU_SOURCE 1
#include <stdint.h>
#include "dc_gspacket.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>
typedef uint32_t u32; typedef uint64_t u64;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define H(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define F(a) (*(volatile float *)(uintptr_t)(a))
#define WLO 0x00700000u
#define WSZ 0x00400000u
#define CTX 0x00900000u
#define TAG 0x00901000u
#define BUF 0x00910000u
#define OBJ 0x00A00000u
#define SUBS 0x00A00100u
#define SETS 0x00A01000u
#define MATT 0x00A02000u
#define MATS 0x00A03000u
#define VENT 0x00A06000u
#define VLST 0x00A07000u
#define MESH 0x00A08000u
#define MTX 0x00A0A000u
#define NST 0x00A0B000u
#define TEXN 0x00A0C000u
#define TEXE 0x00A0C100u
u32 dc_hid_cur[2]; uint32_t dc_gp_at;
u32 __wrap_func_00536420(u32), __wrap_func_00536940(void), __wrap_func_00527CE0(float, float, float), __wrap_func_00537210(u32);
u32 func_00537AE0(u32 a, u32 b, u32 c) { return 0; }
u32 func_00222AB0(u32 a) { return 0; } u32 __real_func_004E4930(u32 a, u32 b, u32 c) { return 0; } u32 __real_func_004E5E40(u32 a) { return 0; }
u32 __real_func_00522E50(u32 a, u32 b, u32 c) { return 0; } u32 __real_func_00528A10(u32 a) { return 0; } u32 __real_func_0052CF60(u32 a) { __wrap_func_00527CE0(0.9f, 0, 0); return 0; }
u32 func_00516560(u32 a, u32 b, float r) { const u32 t[4] = { 0x20, 0, 4, 0x10 }; return t[(a / 4) & 3]; } u32 func_0052C270(u32 a, u32 b) { return (a >> 2) % 5 ? 0 : ~0u; }
static u32 mark(u32 k) { __wrap_func_00527CE0((float)(k & 255) / 255.0f, (float)(k >> 8 & 255) / 255.0f, 0.5f); return 1; }
u32 func_0051E640(u32 a, u32 b) { return mark(a / 64 + b); } u32 func_0051E810(void) { return 0; } u32 func_0051E9E0(void) { return 0; } u32 func_0052BC00(u32 a) { return 0; }
u32 func_00522D50(u32 a) { return mark(W(a) + 77); } u32 func_00522D90(u32 a) { return mark(W(a) + 99); } u32 func_00531770(u32 a) { return 0; }
u32 __wrap_func_00536390(u32);
u32 func_00524A50(u32 a) { __wrap_func_00536390(W(W(a + 0x1C) + 4)); return mark(W(a) + 1000); } u32 func_00529C50(float a, float b, float c, float d) { return 0; } u32 func_00529DB0(u32 a) { return 0; }
u32 func_0052A450(u32 a, u32 b) { return mark(H(a + 6) * 3 + H(b + 6)); } u32 func_0052C140(u32 a, u32 b, u32 c, u32 d) { return mark(a / 8); } u32 func_0052F940(u32 a, u32 b) { return mark(a / 8 + 500); }
u32 func_0052C090(void) { const u32 w = W(0x0089C8F4u) ? 2 : W(0x0089C8F0u) ? 0 : 1; if (W(0x0089C958u) != w) { __wrap_func_00536420(w); W(0x0089C958u) = w; } return 0; }
u32 func_00520B00(u32 a) { return mark(3000 + a); }
u32 func_005184C0(u32 d, u32 a, u32 b) { u32 t[16]; for (int k = 0; k < 16; k++) t[k] = (W(a + 4 * k) * 31 ^ W(b + 4 * k)) & 0x3FFFFFFF; for (int k = 0; k < 16; k++) W(d + 4 * k) = t[k]; return 0; }
static u32 light1(u32 d, u32 n, u32 m) { for (int k = 0; k < 16; k++) W(d + 4 * k) = W(m + 4 * k) * 7 ^ W(n); return 0; }
static u32 env(u32 m, u32 k) { return mark(m / 64 + 7 * k); }
void *mips_resolve(u32 a) { return (void *)light1; }
void *mips_resolve_w(u32 a, u32 b, u32 c, u32 d) { return a == 2 ? (void *)env : (void *)light1; }
static u32 upload(u32 s, u32 n) { const u32 e = W(s), id = (e - TEXE) / 80; if (id % 7 == 6) return -1; if (id % 3) __wrap_func_00537210(0x00A0F000u + 32 * id); return id % 5 == 1 ? 2 : 1; }
void *dc_ic_miss_w(void *ic, u32 a, u32 x, u32 y, u32 z) { return (void *)upload; }
static u64 rs; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
u32 __wrap_func_00523640(u32, u32, u32, u32), __wrap_func_005327C0(u32, u32, u32, u32), __wrap_func_00532C40(u32, u32, u32, u32), __wrap_func_0052C660(u32, u32, u32, u32);
static u32 sum(u32 h, u32 v) { return (h ^ v) * 0x01000193u ^ h >> 13; }
static void mat(u32 a) { for (int k = 0; k < 16; k++) F(a + 4 * k) = ((int)(rnd() % 2001) - 1000) * 1e-3f; }
extern u32 texrun_n;
/* what the chain leaves in the GS registers and in VU1's memory, summed at each mesh; the uploads in their order */
static u64 gsr[128]; static u32 vu[1024 * 4], prog, chain_h, chain_n, chain_pre; static int chain_show; static u32 marks, badmarks, marks4, runs, runm;
/* microprograms: a number for the bits above 7 of the key and for the environment kinds, those of the rigid table behind; the prelit ones (bits 0x1800: 0x1000, none above but 0x2000, no
 * environment map) read no colours of a material: what the chain has at 0x1F0-0x1F2 for them is not looked at */
#define PGMS 0x00A20000u
static u32 pre(void) { const u32 id = (prog - PGMS) / 32; return id == 16 || id == 48 || id == 816 || id == 848; }
static void vu_seen(u32 *d) { memcpy(d, vu, sizeof vu); if (pre()) memset(d + 4 * 0x1F0, 0, 48); }
static void gs(u32 r, u32 lo, u32 hi) { if (r != 0x3F) gsr[r & 127] = (u64)hi << 32 | lo; }
static void chain(u32 t) {
    const u32 a = W(t), q = a & 0xFFFF, ad = W(t + 4), x = W(t + 12);
    if (chain_show) printf("T %08x %08x %08x %08x\n", a, ad, W(t + 8), x);
    if (x >> 24 == 8) { gs(x & 0xFF, ad, x >> 16 & 0xFF); if (x & 0x100) gs((x & 0xFF) + 1, ad, x >> 16 & 0xFF); return; }
    if (x >> 24 == 9) { gs(a >> 8 & 0xFF, ad, (a & 0xFF) << 24 | (x & 0xFFFFFF)); return; }
    if (x >> 24 == 0x0A) return;
    if (x >> 24 == GP_REGS_CODE) {                                                       /* registers together, by place: their values behind the tag */
        static const uint8_t at[0x50] = GP_REG_AT; u32 v = t + 16;
        for (u32 k = 0; k <= GP_REGS; k++) if (x >> k & 1) { u32 r = 0x1B; for (u32 i = 0; i < 0x50; i++) if (at[i] == k + 1) r = i; gs(r, W(v), W(v + 4)); v += 8; }
        return;
    }
    if (x >> 24 == GP_MESHES_CODE) {                                                     /* a run of meshes: each one's registers, then as a mesh's tag with the mark */
        static const uint8_t at[0x50] = GP_REG_AT; u32 v = t + 16;
        for (u32 n = x & 0xFFFF; n; n--) {
            const u32 p = W(v), h = W(v + 4), c = 0x00A0F800u; v += 8;
            for (u32 k = 0; k <= GP_REGS; k++) if (p >> k & 1) { u32 r = 0x1B; for (u32 i = 0; i < 0x50; i++) if (at[i] == k + 1) r = i; gs(r, W(v), W(v + 4)); v += 8; }
            W(c) = 0x30000000u | W(h + 4) / 4; W(c + 4) = h; W(c + 8) = W(t + 8); W(c + 12) = GP_CALL_CODE << 24 | GP_CALL_NEXT; chain(c); runm++;
        }
        runs++; if ((v + 15 & ~15u) != t + 16 + 16 * q) abort();
        return;
    }
    if (x >> 24 == 0x0C) { for (u32 k = 0; k < 4 * q; k++) vu[((x & 0x3FF) * 4 + k) & 4095] = W(ad + 4 * k); return; }
    if (x >> 24 == 0x0B) {
        if (!(x & 1)) {
            static u64 g0[128]; static u32 v0[1024 * 4], p0;                                     /* a mesh marked as the one before but for its texture */
            if (x & 6) {
                if (x & 4) { memcpy(v0 + 4 * 0x1FC, vu + 4 * 0x1FC, 64); memcpy(v0 + 4 * 0x3F8, vu + 4 * 0x3F8, 64); marks4++; }
                static u32 v1[1024 * 4]; vu_seen(v1);
                int bad = !chain_n || p0 != prog || memcmp(v0, v1, sizeof vu);
                for (u32 k = 0; k < 128; k++) if (gsr[k] != g0[k] && k != 0x06 && k != 0x08 && k != 0x14 && k != 0x34 && k != 0x36 && k != 0x3B) bad = 1;
                marks++; badmarks += bad;
                if (bad && getenv("BAD")) { printf("BAD prog %d:", p0 != prog); for (u32 k = 0; k < 128; k++) if (gsr[k] != g0[k]) printf(" %x", k); for (u32 k = 0; k < 4096; k += 4) if (memcmp(v0 + k, vu + k, 16)) printf(" v%x", k / 4); puts(""); }
            }
            memcpy(g0, gsr, sizeof g0); vu_seen(v0); p0 = prog;
            chain_n++; chain_h = sum(sum(chain_h, ad), prog); for (u32 k = 0; k < 256; k++) chain_h = sum(chain_h, ((u32 *)gsr)[k]); for (u32 k = 0; k < sizeof vu / 4; k++) if (v0[k]) chain_h = sum(chain_h, v0[k] + k); if (pre()) chain_pre++; }
        if (chain_show) printf("MESH %u %08x\n", chain_n, chain_h);
        return;
    }
    if (a >> 28 == 5) { chain_h = sum(chain_h, ad); return; }
    if (q >= 0x8000) { prog = ad; return; }
    static u32 w[2 + 4 * 4096]; u32 n = 2 + 4 * q; w[0] = W(t + 8); w[1] = x; for (u32 k = 0; k < 4 * q; k++) w[2 + k] = W(ad + 4 * k);
    for (u32 i = 0; i < n;) {
        const u32 c = w[i++], op = c >> 24, m = c >> 16 & 0xFF;
        if (op == 0x6C) { for (u32 k = 0; k < 4 * m && i < n; k++) vu[((c & 0x3FF) * 4 + k) & 4095] = w[i++]; }
        else if (op == 0x50 || op == 0x51) {
            const u32 e = i + 4 * (c & 0xFFFF);
            while (i < e && i < n) { const u32 l = w[i] & 0x7FFF; if (w[i + 2] != 0xE) { chain_h = sum(chain_h, w[i + 2]); i = e; break; } i += 4; for (u32 k = 0; k < l; k++, i += 4) gs(w[i + 2], w[i], w[i + 1]); }
        } else if (op == 0x20) i++;
        else if (op && op != 0x11 && op != 0x10 && op != 0x01) chain_h = sum(chain_h, c);
    }
}
static int run(int c, char **v) {
    const u32 N = c > 1 ? atoi(v[1]) : 20000; const int show = c > 2 ? atoi(v[2]) : -1;
    int fd = memfd_create("w", 0); if (ftruncate(fd, WSZ)) return 2;
    for (u32 b = 0; b < 0x40000000u; b += 0x10000000u) if (b != 0x10000000u && mmap((void *)(uintptr_t)(b + WLO), WSZ, 3, MAP_SHARED | MAP_FIXED_NOREPLACE, fd, 0) != (void *)(uintptr_t)(b + WLO)) return 2;
    for (u32 seed = 1; seed <= N; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull;
        memset((void *)(uintptr_t)0x00872000u, 0, 0x2000); memset((void *)(uintptr_t)0x0089C000u, 0, 0x3000); memset((void *)(uintptr_t)OBJ, 0, 0x10000);
        for (u32 a = 0x0076A000u; a < 0x0076D000u; a += 4) W(a) = 0x00A0E000u;                      /* program tables */
        for (u32 rg = 0; rg < 2; rg++) for (u32 hi = 0; hi < (rg ? 0x100u : 0x320u); hi += 8) {
            const u32 t = 0x00A30000u + 0x200 * (hi / 8 + 100 * rg), id = hi + 800 * rg;
            for (u32 j = 0; j < 8; j++) W((rg ? 0x0076AF30u : 0x0076A2B0u) + 4 * (hi + j)) = t;
            for (u32 lo = 0; lo < 128; lo++) W(t + 4 * lo) = id + (lo ? 1 + (lo - 1) % 7 : 0);
        }
        for (u32 id = 0; id < 1056; id++) { W(0x0076BC80u + 4 * id) = PGMS - 16 + 32 * id; W(PGMS - 16 + 32 * id) = 0x8000; }
        for (u32 k = 0; k < 4; k++) W(0x0076BA30u + 4 * k) = k + 1;                                  /* the sides' constants */
        W(0x00768C88u) = 1; W(0x00768C8Cu) = 2; W(0x00768C90u) = 3; W(0x00768C94u) = 4; for (u32 k = 0; k < 64; k++) W(0x0089C6A0u + 4 * k) = k % 24; mat(0x00768BF0u);
        W(0x00873F48u) = CTX; W(CTX) = 0; H(CTX + 4) = 0; W(CTX + 0x24) = TAG; W(CTX + 0x2C) = W(CTX + 0x30) = BUF; W(CTX + 0x3C) = W(CTX + 0x40) = W(CTX + 0x44) = W(CTX + 0x48) = 0;
        dc_gp_at = 0;
        const u32 n = 1 + rnd() % 14, nm = n + 4, how = rnd() & 3, calm = rnd() % 4, off = rnd() & 1, vf = rnd() & 1 ? 1 : rnd() & 1 ? 2 : 10;
        W(0x00873CC8u) = TEXN; W(TEXN + 4) = TEXE; for (u32 k = 0; k < 80 * 24; k += 4) W(TEXE + k) = rnd() & 0x1FFFFFFF;
        W(0x00873D48u) = rnd() & 3 ? 1 : 0; W(0x0089C964u) = ~0u; W(0x00872884u) = 2; W(0x00872894u) = W(0x00872898u) = 1;
        for (u32 k = 0; k < 4; k++) mat(MTX + 64 * k);
        mat(0x0089EDD0u); mat(0x0089ED90u);
        W(OBJ + 0x14) = MATT; W(OBJ + 0x18) = 64; W(OBJ + 0x1C) = VENT; W(OBJ + 0x24) = VENT; W(OBJ + 0x38) = 1; W(OBJ + 0x3C) = SUBS;
        W(SUBS) = 0x100 | (rnd() & 2); W(SUBS + 4) = n; W(SUBS + 8) = SETS;
        for (u32 i = 0; i < nm; i++) {                                                               /* materials */
            const u32 m = MATS + 0x100 * i;
            W(MATT + 8 * i) = calm || rnd() % 6 ? 0x400 : rnd() & 1 ? 0x800 : 0x403; W(MATT + 8 * i + 4) = m;
            if (i && rnd() % 4) memcpy((void *)(uintptr_t)m, (void *)(uintptr_t)(m - 0x100), 0x100);
            else { for (u32 k = 0; k < 0x100; k += 4) W(m + k) = rnd() & 0x3F00FFFF; W(m + 0x40) = rnd() % 5 ? 0 : 1u << (rnd() % 31); W(m + 0x44) = rnd() % 8 ? 0x10 : rnd() & 0x70; W(m + 0x50) = calm && rnd() % 4 ? 0x211 : rnd() & 0x20007FFF; }
            H(m + 0x56) = rnd() % 24; if (rnd() & 1) W(m + 0x60) = rnd(); if (rnd() & 1) W(m + 0x64) = rnd();
            if (!(rnd() % 5)) W(m + 4 * (rnd() % 28)) ^= 1u << (rnd() % 24);                         /* one bit of any word */
            if (!(rnd() % 4)) W(m + 0x40) ^= 1;                                                      /* the other side */
            if (!(rnd() % 4)) W(m + 4 * (rnd() % 12)) ^= 1u << (rnd() % 24);                         /* another colour */
            if (off) W(m + 0x40) |= 8;                                                               /* no light: the course models */
            if (!(rnd() % 12)) W(m + 0x50) = (W(m + 0x50) & 0xFF) | 0x2000;                          /* an environment map */
            H(m + 0x56) %= 24;
        }
        for (u32 i = 0; i < 64; i++) { W(VENT + 8 * i) = rnd() % 24 ? 1 : 0x10000; W(VENT + 8 * i + 4) = VLST + 32 * i; W(VLST + 32 * i) = rnd() % 6 ? vf : rnd() & 15; W(VLST + 32 * i + 4) = 3; W(VLST + 32 * i + 8) = MESH + 64 * i;
            W(MESH + 64 * i) = 0x004E4D31u; W(MESH + 64 * i + 4) = 12; }                             /* (a native mesh packet: leaves the constants alone) */
        static u32 nd, mx;
        for (u32 i = 0; i < n; i++) {
            const u32 s = SETS + 0x24 * i;
            if (!i || !(rnd() % 5)) nd = rnd() % 6;
            if (!i || !(rnd() % 4)) mx = rnd() & 3;
            F(s) = F(s + 4) = F(s + 8) = 0.1f * i; F(s + 0xC) = 1.0f; W(s + 0x10) = nd; W(s + 0x14) = mx; W(s + 0x18) = rnd() % 6 ? i : i && rnd() & 1 ? W(s - 0xC) : rnd() % nm; W(s + 0x1C) = rnd() % 64; W(s + 0x20) = i;
        }
        for (u32 i = 0; i < 6; i++) W(NST + 4 * i) = rnd() % 3 ? 0 : (rnd() & 0x423);
        W(0x0089C870u) = W(0x0089C878u) = 0xFFFFFFFFu; W(0x0089C894u) = OBJ; W(0x0089C898u) = MTX; W(0x0089C8A4u) = rnd() % 8 ? 0 : rnd() & 0x1FF00000;
        for (u32 a = 0x0089C8B0u; a <= 0x0089C8E4u; a += 4) W(a) = calm || rnd() % 9 ? 0 : 1u << (rnd() % 3);
        W(0x0089C698u) = rnd() & 1; W(0x0089C69Cu) = rnd() & 1; W(0x0089C97Cu) = W(0x0089C980u) = W(0x0089C958u) = W(0x0089C960u) = W(0x0089C95Cu) = ~0u;
        W(0x008728C0u) = 0x400; W(0x008728C4u) = MATS + 0x100 * (n + 2);                             /* the material of an object in one colour */
        W(0x00873D1Cu) = rnd() & 1;                                                                  /* (with it 0x89C940 follows the texture part's 0x873D24) */
        W(0x00873E24u) = rnd() & 0x20; W(0x00873D08u) = !(rnd() % 12); W(0x0089C8ACu) = 0;
        const u32 nst = rnd() & 1 ? NST : 0;
        for (int pass = 0; pass < 2; pass++) (how == 0 ? __wrap_func_005327C0 : how == 1 ? __wrap_func_00523640 : how == 2 ? __wrap_func_00532C40 : __wrap_func_0052C660)(OBJ, SUBS, MTX, nst);
        { extern void dc_gp_flush(void); dc_gp_flush(); }              /* what still waits belongs to this chain (0x537650) */
        chain_n = chain_h = 0; memset(gsr, 0, sizeof gsr); memset(vu, 0, sizeof vu); prog = 0; chain_show = seed == (u32)show;
        for (u32 t = TAG; t < W(CTX + 0x24); t += 16 + (W(t) >> 28 == 1 ? 16 * (W(t) & 0xFFFF) : 0)) chain(t);
        const u32 h = chain_h, tags = chain_n;
        u32 g = 0;
        for (u32 a = 0x0089C840u; a < 0x0089C9C0u; a += 4) { if (seed == (u32)show) printf("S %x %x\n", a, W(a)); g = sum(g, W(a)); }
        printf("%u %u %08x %08x %08x\n", seed, tags, h, g, sum(sum(1, W(0x00873D24u)), W(0x00873C90u)));
    }
    fprintf(stderr, "test_texrun: %u cases, %u sets the short way, %u marked (%u: with another matrix), %u of them wrongly; %u prelit; %u in %u tags of several\n", N, texrun_n, marks, marks4, badmarks, chain_pre, runm, runs);
    printf("%u\n", badmarks);
    return 0;
}
/* on a stack below 4 GiB: the sources pass addresses of locals as 32-bit words */
static ucontext_t cx, back; static int gc, rc; static char **gv;
static void on(void) { rc = run(gc, gv); }
int main(int c, char **v) {
    gc = c; gv = v; getcontext(&cx);
    cx.uc_stack.ss_sp = mmap(0, 1 << 20, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0); cx.uc_stack.ss_size = 1 << 20; cx.uc_link = &back;
    makecontext(&cx, on, 0); swapcontext(&back, &cx); fflush(stdout); return rc;
}
