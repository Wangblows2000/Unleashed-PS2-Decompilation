/* sprintf / snprintf part of tests/asm_c/test_sprintf.sh: the translated originals (bin2asm + mips2c of SLUS_218.46,
 * the whole call closure) and src/platform/dc_sprintf.c run on identical inputs over the binary's own data image
 * ([0x00600000, 0x00872C00) loaded from the ELF, the rest of the window zero, mapped at its own address). Each case
 * runs the original, keeps the result, restores the inputs and runs the wrap: the work region (format, strings,
 * output: 16 KiB), the reent and the return value must match. Cases: random formats over the handled grammar
 * (flags in any order, digit and * widths / precisions, h, c d i o u x X s %, NULL strings, literal text), formats the
 * wrap must leave to the original (l, hh, p, D O U, bytes >= 0x80, more arguments than registers: the caller's stack
 * area holds the extra slots), snprintf sizes 0 / 1 / truncating / roomy, %s sources and format strings overlapping the
 * output, and the first call with stdio not initialised (__sinit). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32; typedef uint8_t u8;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define S(a) ((char *)(uintptr_t)(a))
#define WLO 0x00600000u
#define WSZ 0x00B00000u
#define IMPURE 0x0077F760u
#define BASE 0x00E00000u   /* work region: format, strings, output */
#define WREG 0x4000u
#define FA (u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32, f32, f32, f32, f32, f32, f32, f32)
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
static int traps;
void h_trapped(const char *s) { if (traps++ < 8) printf("test_sprintf: TRAP %s reached\n", s); }
u32 func_00681230 FA; u32 func_00681140 FA;
u32 __wrap_func_00681230 FA; u32 __wrap_func_00681140 FA;
u32 __real_func_00681230(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14,
                         f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {
    return func_00681230(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
u32 __real_func_00681140(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14,
                         f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {
    return func_00681140(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
extern struct { u32 native, orig; } dc_sprintf_st;
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static long fails, cases;

static u32 reent_lo, reent_n = 0x500;
static u8 save_w[WREG], res_w[WREG], save_r[0x500], res_r[0x500];
/* one call: args[0..7] = a0..t3, stk = the caller's stack slots (8-byte EE slots) past the registers */
static void run(int sn, const u32 *a, const u32 *stk, int nstk, const char *what) {
    u32 r[2];
    memcpy(save_w, S(BASE), WREG); memcpy(save_r, S(reent_lo), reent_n);
    for (int pass = 0; pass < 2; pass++) {
        if (pass) { memcpy(res_w, S(BASE), WREG); memcpy(res_r, S(reent_lo), reent_n);
                    memcpy(S(BASE), save_w, WREG); memcpy(S(reent_lo), save_r, reent_n); }
        h_sp = 0;
        u64 *ca = (u64 *)(h_stack + sizeof h_stack - 64);   /* the translated original's incoming area (frame + 160) */
        for (int i = 0; i < 8; i++) ca[i] = i < nstk ? (u64)(int64_t)(int32_t)stk[i] : 0x5A5A5A5A5A5A5A5Aull;
        dc_mips_argsp = (u32)(uintptr_t)ca;
        if (!pass) r[0] = (sn ? func_00681140 : func_00681230)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], 0, 0, 0, 0, 0, 0, 0, 0);
        else r[1] = (sn ? __wrap_func_00681140 : __wrap_func_00681230)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], 0, 0, 0, 0, 0, 0, 0, 0);
    }
    cases++;
    int bw = memcmp(res_w, S(BASE), WREG) != 0, br = memcmp(res_r, S(reent_lo), reent_n) != 0;
    if ((r[0] != r[1] || bw || br) && fails++ < 12) {
        u32 fmt = sn ? a[2] : a[1], out = a[0];
        printf("test_sprintf: MISMATCH (%s) %s fmt \"%s\" size %u: ret %d / %d%s%s\n", what, sn ? "snprintf" : "sprintf",
               fmt - BASE < WREG ? (const char *)res_w + (fmt - BASE) : S(fmt), sn ? a[1] : 0, (int)r[0], (int)r[1],
               bw ? " work region differs" : "", br ? " reent differs" : "");
        if (out - BASE < WREG) printf("  orig  \"%.80s\"\n  native \"%.80s\"\n", (const char *)res_w + (out - BASE), S(out));
    }
}

/* ---- random formats ---- */
static const u32 edge[] = { 0, 1, 7, 8, 9, 10, 15, 16, 99, 100, 255, 256, 0x7FFF, 0x8000, 0xFFFF, 0x10000, 0x7FFFFFFF,
                            0x80000000u, 0xFFFFFFFFu, 0xFFFFFFFEu, 0xFFFF8000u, 0xFFFF7FFFu, 12345, 0xDEADBEEFu };
static u32 rval(void) { u32 r = rnd() % 4; return r == 0 ? edge[rnd() % (sizeof edge / 4)] : r == 1 ? rnd() % 200 : r == 2 ? (rnd() << 16 | rnd()) : (u32)-(int32_t)(rnd() % 1000); }
static u32 strp[8];
static void mkstrings(void) {   /* strings at BASE + 0x400 + 64 i */
    static const char *w[] = { "", "a", "ring", "SCORE", "Time 00:00", "x\x7f y", "0123456789abcdefghijklmnopqrstuvwxyz", "%d" };
    for (int i = 0; i < 8; i++) { strp[i] = BASE + 0x400 + 64 * i; strcpy(S(strp[i]), w[i]); }
}
static int gen(char *f, u32 *args, int *na, int allow_odd) {   /* -> a format and its arguments; 1 = handled kind */
    int n = 0, conv = rnd() % 7, handled = 1;
    char *p = f;
    for (int c = 0; c <= conv; c++) {
        for (int k = rnd() % 5; k > 0; k--) {
            char ch = (char)(' ' + rnd() % 95);
            if (ch == '%') ch = '/';
            if (allow_odd && rnd() % 200 == 0) { ch = (char)0xC0; handled = 0; }
            *p++ = ch;
        }
        if (c == conv || n > 11) break;   /* at most 14 arguments: 6 registers + the 8 stack slots */
        *p++ = '%';
        for (int k = rnd() % 4; k > 0; k--) *p++ = " #-+0"[rnd() % 5];
        u32 wsel = rnd() % 6;
        if (wsel == 1) p += sprintf(p, "%u", 1 + rnd() % 30);
        else if (wsel == 2) { *p++ = '*'; args[n++] = (u32)((int)(rnd() % 61) - 30); }
        u32 psel = rnd() % 6;
        if (psel == 1) *p++ = '.';
        else if (psel == 2) p += sprintf(p, ".%u", rnd() % 13);
        else if (psel == 3) { *p++ = '.'; *p++ = '*'; args[n++] = (u32)((int)(rnd() % 25) - 5); }
        if (rnd() % 6 == 0) *p++ = 'h';
        char cv = "cdiouxXs%"[rnd() % 9];
        if (allow_odd && rnd() % 40 == 0) {
            static const char *odd[] = { "l", "hh", "p", "D", "O", "U", "lu", "lx" };
            const char *o = odd[rnd() % 8];
            p += sprintf(p, "%s", o); handled = 0;
            if (o[0] == 'l' || o[0] == 'h') *p++ = "dux"[rnd() % 3];
            args[n++] = rval();
            continue;
        }
        *p++ = cv;
        if (cv == 's') args[n++] = rnd() % 10 == 0 ? 0 : strp[rnd() % 8];
        else if (cv != '%') args[n++] = rval();
    }
    if (allow_odd && rnd() % 50 == 0) { *p++ = '%'; if (rnd() & 1) *p++ = '5'; }   /* '%' at the end */
    *p = 0;
    *na = n;
    return handled;
}
static void random_cases(long iters) {
    mkstrings();
    for (long it = 0; it < iters; it++) {
        char f[256]; u32 args[16]; int na;
        gen(f, args, &na, 1);
        const u32 fmt = BASE, out = BASE + 0x2000;
        strcpy(S(fmt), f);
        memset(S(out), 0xEE, 0x1000);
        const int sn = rnd() % 3 == 0;
        u32 a[8], stk[8] = { 0 };
        const int nreg = sn ? 5 : 6;
        a[0] = out;
        if (sn) { static const u32 sz[] = { 0, 1, 2, 5, 10, 50, 200, 0xFFF }; a[1] = sz[rnd() % 8]; a[2] = fmt; }
        else a[1] = fmt;
        for (int i = 0; i < nreg; i++) a[8 - nreg + i] = i < na ? args[i] : 0x7777u;
        for (int i = nreg; i < na && i - nreg < 8; i++) stk[i - nreg] = args[i];
        run(sn, a, stk, na > nreg ? na - nreg : 0, "random");
    }
}

/* ---- overlaps ---- */
static void ov(int sn, u32 out, u32 size, u32 fmt, const char *fs, u32 x, u32 y, const char *init) {
    u32 a[8] = { out, 0, 0, 0, 0, 0, 0, 0 };
    if (init) strcpy(S(BASE + 0x3000), init);
    if (fs) strcpy(S(fmt), fs);
    if (sn) { a[1] = size; a[2] = fmt; a[3] = x; a[4] = y; } else { a[1] = fmt; a[2] = x; a[3] = y; }
    run(sn, a, 0, 0, "overlap");
}
static void overlap_cases(void) {
    const u32 b = BASE + 0x3000;   /* buffer holding "abc..." */
    for (int sn = 0; sn < 2; sn++) {
        u32 sz = sn ? 64 : 0;
        ov(sn, b, sz, BASE, "%s%d", b, 42, "abc");          /* append idiom: source = output at offset 0 */
        ov(sn, b, sz, BASE, "%8s|", b, 0, "abc");           /* padding written over the source first */
        ov(sn, b, sz, BASE, "%-8s|", b, 0, "abc");
        ov(sn, b, sz, BASE, "x%s", b, 0, "abc");            /* literal before the source */
        ov(sn, b, sz, BASE, "x%s", b, 0, "");
        ov(sn, b + 1, sz, BASE, "%s", b, 0, "abcdef");      /* output inside the source */
        ov(sn, b, sz, BASE, "%d%s", 7, b + 1, "abcdef");    /* source after the first conversion's output */
        ov(sn, b, sz, BASE, "%s%s", b, b, "ab");
        ov(sn, b, sz, b + 16, "%d-%d", 1, 2, "abc");        /* format past the written range */
        ov(sn, b, sz, b + 2, "%d-%d!", 123, 456, "ab");     /* format inside the written range */
        ov(sn, b, sz, b + 5, "%d-%d!", 1, 2, "ab");
        ov(sn, b, sz, b, "%d", 1, 0, 0);                    /* format = output */
        ov(sn, b, sz, b + 1, "%5dA%dZ", 1, 2, 0);           /* output overtakes the parse */
        ov(sn, b, sz, b + 1, "%6dAB%dZ", 1, 2, 0);          /* ... and a literal lands on the next spec */
    }
    ov(1, b, 3, BASE, "%s-%d", b, 12345, "abcdef");          /* truncation with overlap */
    ov(1, b, 1, BASE, "x%s", b, 0, "abc");
}

int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0)
        != (void *)(uintptr_t)WLO) { printf("test_sprintf: cannot map the PS2 window\n"); return 2; }
    FILE *e = fopen("../../orig/SLUS_218.46", "rb");
    if (!e) { printf("test_sprintf: no ../../orig/SLUS_218.46\n"); return 2; }
    static u8 hdr[0x1000]; fread(hdr, 1, sizeof hdr, e);
    u32 phoff = *(u32 *)(hdr + 0x1C); uint16_t phes = *(uint16_t *)(hdr + 0x2A), phn = *(uint16_t *)(hdr + 0x2C);
    for (int i = 0; i < phn; i++) {   /* the data image of the PT_LOAD segments inside the window */
        const u32 *ph = (const u32 *)(hdr + phoff + i * phes);
        if (ph[0] != 1 || !ph[4]) continue;
        u32 lo = ph[2] > WLO ? ph[2] : WLO, hi = ph[2] + ph[4];
        if (hi <= lo) continue;
        fseek(e, (long)(ph[1] + lo - ph[2]), SEEK_SET);
        if (fread(S(lo), 1, hi - lo, e) != hi - lo) { printf("test_sprintf: short read\n"); return 2; }
    }
    fclose(e);
    reent_lo = M32(IMPURE);
    if (reent_lo - WLO >= WSZ) { printf("test_sprintf: _impure_ptr %08x outside the window\n", reent_lo); return 2; }
    /* stdio not initialised yet: the original runs __sinit (the wrap must leave it to it) */
    { u32 a[8] = { BASE + 0x2000, BASE, 5, 0, 0, 0, 0, 0 }; strcpy(S(BASE), "<%d>"); M32(reent_lo + 0x38) = 0; run(0, a, 0, 0, "__sinit"); }
    M32(reent_lo + 0x38) = 1;
    overlap_cases();
    random_cases(200000);
    printf("test_sprintf: %ld cases (%u native, %u original), %d traps: %s (%ld mismatches)\n", cases,
           dc_sprintf_st.native, dc_sprintf_st.orig, traps, fails || traps ? "FAIL" : "PASS", fails);
    return fails || traps || dc_sprintf_st.native < (u32)cases / 2;
}
