/* Host part of tests/asm_c/test_displist.sh: the displayer list walk func_000D2E10 with DisplayerBase's v1 (func_000D28B0) and the
 * member-pointer call (dc_ptmf.c), translated, against the native walk of src/pvr/dc_gfx_policy.c. Random lists: list and node
 * flags, runs of equal keys, DisplayerBase and other v1, owners that are 0 / flagged, plain / virtual member pointers
 * with this deltas; a call may flag, unlink or append nodes behind it, rewrite the run counter's successor keys, or walk a
 * second list (nested). The owner classes are none of the policy's (particles / decoration are drawn or not by the wrap in
 * both). Compared: the call log with the run counter, `this` and displayer of every call, and memory. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint16_t u16; typedef uint8_t u8; typedef float f32; typedef uint64_t u64;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M16(a) (*(volatile u16 *)(uintptr_t)(a))
#define FA u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19
#define FT u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
#define LO 0x00870000u
#define SZ 0x00080000u
#define RUN 0x00872C68u
#define M8(a) (*(u8 *)(uintptr_t)(a))
#define VT_BASE 0x00880000u
#define VT_OTHER 0x00880040u
#define VT_OWN 0x00880080u
#define LIST(l) (0x00881000u + 0x40u * (l))
#define NODE(i) (0x00882000u + 0x40u * (i))
#define OWN(i) (0x00890000u + 0x80u * (i))
#define NN 40u
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i, dc_rmemo[4096];
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *, u32) { abort(); }
void mips_trap_insn(const char *, const char *) { abort(); }
u32 func_000D2E10(FT); u32 func_000D28B0(FT); u32 __wrap_func_000D2E10(u32);
u32 __wrap_DisplayerBase_vfunc01(u32);
u32 dc_nncull_chip, dc_nncull_own, dc_nncull_pic;
u32 dc_disp_coming(const u32 *, u32);
}
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 lg[2][1 << 16], nl[2], pass_, nest;
static void L(u32 v) { if (nl[pass_] >= 1 << 16) abort(); lg[pass_][nl[pass_]++] = v; }
static u32 hsh(u32 a, u32 b) { u32 h = a * 2654435761u ^ b * 0x9E3779B1u; h ^= h >> 15; h *= 0x85EBCA6Bu; return h ^ h >> 13; }
static u32 seed_;
static void walk(u32 l) { if (pass_) __wrap_func_000D2E10(l); else func_000D2E10(l, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
/* dc_disp_coming, asked in the first call of a list where nothing changes: exactly the chips that the solid pass (0x113570) of this list draws */
static u32 quiet, asked, said, ask[32], solid[NN], come_n; static long come_bad;
static void coming(void) {
    if (!pass_ || !quiet || asked) return;
    asked = 1;
    for (u32 i = 0; i < 32; i++) ask[i] = OWN(hsh(seed_, i + 77) % NN);
    said = dc_disp_coming(ask, 32);
}
static void coming_end(void) {
    if (asked) for (u32 i = 0; i < 32; i++) { const u32 s = solid[(ask[i] - OWN(0)) / 0x80]; come_n += s; if ((said >> i & 1) != s) come_bad++; }
    asked = 0; memset(solid, 0, sizeof solid);
}
static void act(u32 n) {   /* what a draw call may do to the lists; the same in both passes */
    if (quiet) return;
    const u32 h = hsh(seed_, nl[pass_]), i = (n - NODE(0)) / 0x40;
    switch (h & 31) {
    case 0: M16(NODE((h >> 8) % NN) + 4) ^= 1; break;                       /* flag a node */
    case 1: { const u32 x = M32(n + 0x10); if (x) M32(n + 0x10) = M32(x + 0x10); break; }   /* unlink the next */
    case 2: M32(NODE((h >> 8) % NN) + 8) = h >> 20 & 3; break;              /* another key */
    case 3: M32(RUN) = 1000 + i; break;                                     /* the run counter itself */
    case 4: if (nest < 2) { nest++; walk(LIST((h >> 8) & 3)); nest--; } break;
    case 5: M16(OWN((h >> 8) % NN) + 4) ^= 0x10; break;                     /* flag an owner */
    }
}
extern "C" {
static u32 v_member(FA) { coming(); L(0x11); L(M32(RUN)); L(a0); L(a1); act(a1); return a0 ^ 0x5555; }     /* (owner->*pmf)(displayer) */
static u32 v_member2(FA) { coming(); L(0x22); L(M32(RUN)); L(a0); L(a1); act(a1); return a0; }
static long idle[2], drawn[2];
/* a stage chip's draws: what 0x113570 / 0x113790 (near = 0) and 0x113900 (1) do first */
static u32 v_chip(u32 c, u32 d, u32 near) {
    const u8 *b = (const u8 *)(uintptr_t)c;
    if (!b[0x28] || (b[0x2E] == 1 && (int32_t)M32(c + 0x40) >= 0) != (int)near) { idle[pass_]++; return 0; }
    coming();
    drawn[pass_]++; L(0x44 + near); L(M32(RUN)); L(c); L(d); L(dc_nncull_chip * pass_ == c * pass_); act(d); return 0;
}
static u32 v_chip0(FA) { return v_chip(a0, a1, 0); }
static u32 v_solid(FA) { const u32 k = nl[pass_], r = v_chip(a0, a1, 0); if (nl[pass_] != k) solid[(a0 - OWN(0)) / 0x80] = 1; return r; }
static u32 v_chip1(FA) { return v_chip(a0, a1, 1); }
static u32 v_other(FA) { coming(); L(0x33); L(M32(RUN)); L(a0); act(a0); return a0; }                   /* v1 of another class */
u32 DisplayerBase_vfunc01(u32);
static long base_calls[2];   /* DisplayerBase's v1 reached through a resolved call: none in the native walk */
static u32 v_base(FA) { base_calls[pass_]++; return pass_ ? __wrap_DisplayerBase_vfunc01(a0) : func_000D28B0(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19); }
void *mips_resolve(u32 a) {
    if (a == (u32)(uintptr_t)DisplayerBase_vfunc01) a = 0x000D28B0;   /* the word of a disc: tools/make_psdata.py --fnptr */
    switch (a) {
    case 0x000D28B0: return (void *)v_base; case 0x00100011: return (void *)v_member;
    case 0x00100022: return (void *)v_member2; case 0x00100033: return (void *)v_other;
    case 0x00113570: return (void *)v_solid; case 0x00113790: return (void *)v_chip0; case 0x00113900: return (void *)v_chip1;
    }
    printf("test_displist: computed call to %08x\n", a); abort();
}
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
}
static u8 s0[SZ], s1[SZ];
int main(void) {
    if (mmap((void *)(uintptr_t)LO, SZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)LO) { printf("map\n"); return 2; }
    long bad = 0, calls = 0;
    for (u32 seed = 1; seed <= 20000; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull; seed_ = seed; quiet = seed % 5 == 1;
        memset((void *)(uintptr_t)LO, 0, SZ);
        M32(VT_BASE + 0xC) = seed & 3 ? (u32)(uintptr_t)DisplayerBase_vfunc01 : 0x000D28B0; M32(VT_OTHER + 0xC) = 0x00100033;
        M32(VT_OWN + 0x10) = 0x00100011; M32(VT_OWN + 0x14) = 0x00100022;
        for (u32 i = 0; i < NN; i++) {
            const u32 n = NODE(i), o = OWN(i);
            M16(n + 4) = rnd() % 6 == 0 ? rnd() & 0xFFFF : rnd() & 0xFFFE;
            M32(n + 8) = rnd() % 3 ? rnd() & 1 : rnd() % 9 == 0 ? 0xFFFFFFFFu : rnd() & 7;
            M32(n + 0x18) = rnd() % 5 ? VT_BASE : VT_OTHER;
            M32(n + 0x28) = rnd() % 9 ? o : 0;
            const u32 delta = rnd() & 3 ? 0 : 0x20;
            M32(n + 0x1C) = delta;
            if (rnd() & 1) { M32(n + 0x20) = 0xFFFFFFFFu; M32(n + 0x24) = rnd() & 1 ? 0x00100011 : 0x00100022; }
            else { M32(n + 0x20) = rnd() & 1 ? 0x10 : 0x14; M32(n + 0x24) = 0x1C; }
            M16(o + 4) = rnd() % 5 == 0 ? rnd() & 0xFFFF : rnd() & 0xFFEE;
            M32(o + 0x1C) = VT_OWN; M32(o + 0x3C) = VT_OWN;
            if (rnd() % 3 == 0) {   /* a chip */
                static const u32 fn[4] = {0x00113570, 0x00113790, 0x00113900, 0x00100011};
                M32(o + 0x1C) = 0x0084B070u; M8(o + 0x28) = rnd() & 1; M8(o + 0x2E) = rnd() % 3; M32(o + 0x40) = rnd() & 1 ? 5 : 0xFFFFFFFFu;
                M32(n + 0x1C) = 0; M32(n + 0x20) = 0xFFFFFFFFu; M32(n + 0x24) = fn[rnd() & 3];
            }
        }
        u32 i = 0;
        for (u32 l = 0; l < 4; l++) {   /* four lists of up to 10 nodes */
            const u32 k = rnd() % 11; u32 link = LIST(l) + 0x1C;
            M32(LIST(l) + 4) = rnd() % 8 == 0 ? rnd() : rnd() & ~1u;
            for (u32 j = 0; j < k; j++, i++) { M32(link) = NODE(i); link = NODE(i) + 0x10; }
        }
        M32(RUN) = rnd();
        M32(0x008714B4u) = 64;   /* particle cap: the wrap sets it on the first draw of a frame (DC_GFX_PART_CAP) */
        memcpy(s0, (void *)(uintptr_t)LO, SZ);
        for (pass_ = 0; pass_ < 2; pass_++) {
            memcpy((void *)(uintptr_t)LO, s0, SZ); nl[pass_] = 0; nest = 0;
            for (u32 l = 0; l < 4; l++) { h_sp = 0; memset(solid, 0, sizeof solid); asked = 0; walk(LIST(l)); L(M32(RUN)); if (pass_) coming_end(); }
            if (!pass_) memcpy(s1, (void *)(uintptr_t)LO, SZ);
        }
        calls += nl[0];
        if ((nl[0] != nl[1] || memcmp(lg[0], lg[1], nl[0] * 4) || memcmp(s1, (void *)(uintptr_t)LO, SZ)) && bad++ < 5) printf("test_displist: seed %u DIFFERENT (log %u / %u)\n", seed, nl[0], nl[1]);
    }
    if (base_calls[1] || base_calls[0] < 1000 || idle[1] || idle[0] < 1000 || drawn[0] < 1000) bad++;
    if (come_bad || come_n < 1000) { printf("test_displist: chips to come: %u, %ld wrong\n", come_n, come_bad); bad++; }   /* no idle chip is called */
    printf("test_displist: 20000 list sets, %ld log words, DisplayerBase v1 calls %ld -> %ld, %ld different (chip draws %ld, idle %ld -> %ld): %s\n", calls, base_calls[0], base_calls[1], bad, drawn[0], idle[0], idle[1], bad ? "FAIL" : "PASS");
    return bad != 0;
}
