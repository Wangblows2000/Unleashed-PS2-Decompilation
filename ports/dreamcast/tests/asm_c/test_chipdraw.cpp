/* Host part of tests/asm_c/test_chipdraw.sh: the chip draw (func_00113570, func_00113790, func_00113A20, func_000D9580), translated,
 * against src/platform/dc_chipdraw.c, on random chips. The object / node tests, posed draws, matrix product, texture and shadow
 * functions are stubs that log their arguments (matrices by content). A model with no sub-object of the pass's type: the
 * translation's model calls are left out of its log and its node status is not compared; the native must make none. */
#include <signal.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint16_t u16; typedef uint8_t u8; typedef float f32; typedef uint64_t u64;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M8(a) (*(volatile u8 *)(uintptr_t)(a))
#define FA u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19
#define FT u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
#define Z8 0, 0, 0, 0, 0, 0, 0, 0
#define LO 0x00810000u
#define SZ 0x000A0000u
#define CHIP 0x008A0000u
#define MODEL(i) (0x008A1000u + 0x100u * (i))
#define OBJ(i) (0x008A2000u + 0x100u * (i))
#define SUBS(i) (0x008A3000u + 0x100u * (i))
#define STAT(i) (0x008A4000u + 0x100u * (i))
#define OWNER 0x008A5000u
#define CAM 0x008A6000u
extern "C" {
u32 dc_hid_cur[2]; int dc_hid_part(u32) { return 0; }   /* dc_hidden.c (test_hidden.sh): nothing hidden here */
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i, dc_rmemo[4096];
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *, u32) { abort(); }
void mips_trap_insn(const char *, const char *) { abort(); }
u32 func_00113570(FT); u32 func_00113790(FT); u32 func_00113A20(FT); u32 func_000D9580(FT);
u32 __wrap_func_00113570(u32); u32 __wrap_func_00113790(u32); u32 __wrap_func_00113A20(u32, u32, u32); u32 __wrap_func_000D9580(u32, u32, u32, u32);
}
extern "C" { void __wrap_func_00108680(u32, u32, u32); extern u32 dc_ns_key[64][8]; void __real_func_0029E220(u32, u32, u32) { abort(); }
void __real_func_00108680(u32 o, u32, u32 f) { M32(o) = f; } }   /* here a "file" is its object */
static void touched(int) { static const char m[] = "test_chipdraw: a model not drawn: its file was read\n"; (void)!write(1, m, sizeof m - 1); _exit(1); }
static void files(int on) { mprotect((void *)(uintptr_t)OBJ(0), 0x2000, on ? PROT_READ | PROT_WRITE : PROT_NONE); }   /* the pages of OBJ and SUBS */
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 lg[2][4096], nl[2], pass_, mute, seed_;
static void L(u32 v) { if (nl[pass_] >= 4096) abort(); lg[pass_][nl[pass_]++] = v; }
static u32 hsh(u32 a, u32 b) { u32 h = a * 2654435761u ^ b * 0x9E3779B1u; h ^= h >> 15; h *= 0x85EBCA6Bu; return h ^ h >> 13; }
static void LM(u32 m) { for (int i = 0; i < 16; i++) L(M32(m + 4 * i)); }
static bool any(u32 obj, u32 mask, u32 flags) {
    const u32 n = M32(obj + 0x38);
    if (!n) return false;
    if (flags & 0x1101 || M32(0x0089C8AC) || mask == 0x80000000) return true;
    for (u32 i = 0; i < n; i++) { const u32 t = M32(M32(obj + 0x3C) + 0x14 * i); if ((t & mask & 7) && (t & mask & 0x300)) return true; }
    return false;
}
#define QUIET if (mute && !pass_) return 0
extern "C" {
u32 func_005184C0(FA) { for (int i = 0; i < 16; i++) M32(a0 + 4 * i) = hsh(M32(a1 + 4 * i), M32(a2 + 4 * i)); QUIET; L(1); L(a1); L(a2); return 0; }
u32 func_005169E0(FA) { QUIET; L(2); L(a0); LM(a1); const u32 r = hsh(seed_, 2) % 5; if (pass_ && r != 1) files(1); return r; }
u32 func_005325B0(FA) { QUIET; L(3); L(a0); L(a1); LM(a2); L(a3); for (int i = 0; i < 16; i++) L(M32(a0 + 4 * i)); return 0; }
u32 func_00532A40(FA) { QUIET; L(4); L(a0); LM(a1); L(a2); L(a3); L(t0); return 0; }
u32 func_00532F30(FA) { QUIET; L(5); L(a0); LM(a1); L(a2); L(a3); L(t0); return 0; }
u32 func_000D9650(FA) { QUIET; L(6); L(a0); L(a1); L(a2); L(a3); L(t0); return 0; }
u32 func_000D9740(FA) { QUIET; L(7); L(a0); L(a1); L(a2); L(a3); L(t0); L(t1); return 0; }
u32 func_000D9B00(FA) { QUIET; L(8); L(a0); L(a1); L(a2); L(a3); L(t0); return 0; }
u32 func_000DF3A0(FA) { L(9); L(a0); L(a1); L(M32(a0)); L(M8(0x00872DBB)); L(M32(0x00873E24)); return 0; }
u32 func_0051EDE0(FA) { L(10); L(a0); L(M32(0x00872CB4)); L(M32(0x00873D08)); L(M32(0x00872DB8)); return 0; }
u32 func_000DAB50(FA) { if (M32(a0 + 0x10) == M32(0x00815CA0)) return func_0051EDE0(M32(a0 + 0xC), a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    L(11); L(a0); L(M32(0x00872CB4)); L(M32(0x00873D08)); return 0; }
u32 func_005160C0(FA) { L(12); L(a0); L(a1); u32 u; memcpy(&u, &f12, 4); L(u); static const u32 r[6] = {0x10, 2, 0, 0x20, 4, 0xC}; return r[hsh(seed_, 3) % 6]; }
static u32 v_cam(FA) { L(13); L(a0); return CAM + 0x100; }
void *mips_resolve(u32 a) { if (a != 0x00100011) abort(); return (void *)v_cam; }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
}
static u8 s0[SZ], s1[SZ];
int main(void) {
    if (mmap((void *)(uintptr_t)LO, SZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)LO) { printf("map\n"); return 2; }
    signal(SIGSEGV, touched);
    long bad = 0, words = 0, empty = 0, drawn = 0;
    const u32 N = getenv("CASES") ? atoi(getenv("CASES")) : 60000;
    for (u32 seed = 1; seed <= N; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull; seed_ = seed;
        memset((void *)(uintptr_t)LO, 0, SZ);
        for (u32 a = CHIP; a < CHIP + 0x200; a += 4) M32(a) = rnd();
        for (u32 a = 0x0087C1E0; a < 0x0087C220; a += 4) M32(a) = rnd();
        for (u32 a = 0x00872DB8; a < 0x00872DBC; a++) M8(a) = rnd() & 1;
        M32(0x00873D08) = rnd(); M32(0x00873E24) = rnd(); M32(0x00873E28) = rnd(); M32(0x00872CB4) = rnd(); M32(0x00815CA0) = rnd() & 3;
        M32(0x0089C8AC) = rnd() % 9 == 0;
        M32(CHIP + 0x194) = rnd() % 9; M8(CHIP + 0x28) = rnd() % 9; M8(CHIP + 0x2E) = rnd() & 1; M8(CHIP + 0x2B) = rnd() & 1; M8(CHIP + 0x2A) = rnd() & 1;
        M8(CHIP + 0x2F) = rnd() & 1; M32(CHIP + 0x4C) = rnd() % 4 ? 8 : rnd() & 15; M32(CHIP + 0xFC) = rnd() & 3; M32(CHIP + 0x108) = rnd() & 3;
        M32(CHIP + 0x68) = MODEL(0); M32(CHIP + 0x70) = MODEL(1); M32(CHIP + 0x110) = OBJ(2);
        for (u32 i = 0; i < 3; i++) {
            M32(MODEL(i) + 4) = OBJ(i); M32(MODEL(i) + 0x14) = STAT(i);
            M32(OBJ(i) + 0xC) = rnd(); M32(OBJ(i) + 0x28) = rnd() & 15; M32(OBJ(i) + 0x38) = rnd() % 5; M32(OBJ(i) + 0x3C) = SUBS(i);
            for (u32 k = 0; k < 5; k++) M32(SUBS(i) + 0x14 * k) = (1u << rnd() % 3) | (rnd() & 1 ? 0x100 : 0x200) | (rnd() & 0xFFFFFC00);
            for (u32 k = 0; k < 16; k++) M32(STAT(i) + 4 * k) = rnd();
        }
        M32(0x00872D68) = OWNER; M32(OWNER) = rnd() & 3 ? OWNER + 0x10 : 0; M32(OWNER + 0x10) = rnd() & 3 ? OWNER + 0x20 : 0;
        M32(OWNER + 0x20 + 0x120) = rnd() & 1; M32(OWNER + 0x20 + 0xDC) = rnd(); M32(OWNER + 0x20 + 0x14C) = rnd(); M32(OWNER + 0x20 + 0x154) = rnd();
        /* an owner of 0: the words of address 0 are the owner's own; not mapped here, so no such sky */
        if (!M32(OWNER) || !M32(OWNER + 0x10)) M8(CHIP + 0x2A) = 0;
        M32(0x00872CAC) = CAM; M32(CAM) = CAM + 0x40; M32(CAM + 0x40 + 0x24) = 0x00100011;
        const u32 what = rnd() % 5, kind = what == 4 ? 0 : M32(CHIP + 0x24) & 3, obj = kind == 0 ? OBJ(0) : kind == 2 ? OBJ(1) : OBJ(2);
        const u32 neg = (int32_t)M32(CHIP + 0x40) < 0;
        static const u32 ms[5] = {0x307, 0x302, 0x101, 0x80000000, 0x204}, fs[6] = {0, 2, 0x60, 0x100, 0x1001, 0x62};
        const u32 mask = what < 2 ? (neg ? 0x305 : 0x307) : what == 2 ? 0x302 : ms[rnd() % 5], flags = what < 2 ? (neg ? 0x60 : 0) : what == 2 ? 0 : fs[rnd() % 6];
        const bool res = seed & 1;   /* the objects' resident entries (dc_nnsphere.c): then no read of a model that is not drawn */
        memset(dc_ns_key, 0, sizeof dc_ns_key);
        for (u32 i = 0; i < 3; i++) { M32(OBJ(i) + 0x30) = SUBS(i) + 0x80; M32(SUBS(i) + 0x80) = 0xB; if (res) __wrap_func_00108680(CAM + 0x200, 0, OBJ(i)); }
        /* the object at chip + 0x110: a copy of the chip's model with its sub-object list; the entry at its address is a released file's */
        M32(OBJ(2) + 0x38) = M32(OBJ(M32(CHIP + 0x24) >> 1 & 1) + 0x38); M32(OBJ(2) + 0x3C) = M32(OBJ(M32(CHIP + 0x24) >> 1 & 1) + 0x3C);
        const bool a = any(obj, mask, flags); mute = !a;
        memcpy(s0, (void *)(uintptr_t)LO, SZ);
        for (pass_ = 0; pass_ < 2; pass_++) {
            memcpy((void *)(uintptr_t)LO, s0, SZ); nl[pass_] = 0; h_sp = 0;
            if (pass_ && res) files(0);
            if (!pass_) switch (what) {
                case 0: case 1: func_00113570(CHIP, 0, 0, 0, 0, 0, 0, 0, Z8); break;
                case 2: func_00113790(CHIP, 0, 0, 0, 0, 0, 0, 0, Z8); break;
                case 3: func_00113A20(CHIP, mask, flags, 0, 0, 0, 0, 0, Z8); break;
                case 4: func_000D9580(CHIP + 0x120, MODEL(0), mask, flags, 0, 0, 0, 0, Z8); break;
            } else switch (what) {
                case 0: case 1: __wrap_func_00113570(CHIP); break;
                case 2: __wrap_func_00113790(CHIP); break;
                case 3: __wrap_func_00113A20(CHIP, mask, flags); break;
                case 4: __wrap_func_000D9580(CHIP + 0x120, MODEL(0), mask, flags); break;
            }
            if (pass_) files(1);
            if (!a) memset((void *)(uintptr_t)STAT(0), 0, 0x300);
            if (!pass_) memcpy(s1, (void *)(uintptr_t)LO, SZ);
        }
        words += nl[0]; empty += !a; drawn += nl[0] > 20;
        if ((nl[0] != nl[1] || memcmp(lg[0], lg[1], nl[0] * 4) || memcmp(s1, (void *)(uintptr_t)LO, SZ)) && bad++ < 5) printf("test_chipdraw: seed %u call %u kind %u DIFFERENT (log %u / %u)\n", seed, what, kind, nl[0], nl[1]);
    }
    if (empty < N / 12 || drawn < N / 12) bad++;
    printf("test_chipdraw: %u calls, %ld log words, %ld with nothing to draw, %ld drawn, %ld different: %s\n", N, words, empty, drawn, bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
