/* fpsem_probe.h: SH-4 FPU event counter for a private flycast interpreter build (docs/ABI_AUDIT.md section 17).
 * Included by a copy of core/hw/sh4/interpr/sh4_interpreter.cpp (tools/audit/fpsem/build_flycast.sh); every F-line
 * opcode runs between fpsem_pre() and fpsem_post(). Enabled by FPSEM_OUT=<file> (FLYCAST_INTERP=1 selects the
 * interpreter). Counts per (pc, event): inf/NaN/denormal results and operands, zero divisors, negative sqrt, NaN/inf
 * compares, out-of-range ftrc, inf/NaN/denormal loads into FPU registers, arithmetic run with RM != round-to-zero or
 * DN = 0, double precision. The table is rewritten (tmp + rename) every ~2 s of wall time (checked every 4096 FPU
 * ops; flycast-headless leaves with _exit, so atexit is a fallback only).
 * Row: pc, event, count, then for the first occurrence: a, b (operands; loads: value, address) and the caller (PR).
 * FPSEM_WATCH=<hex>[,<hex>...] (up to 8 words) also hooks every opcode and records each 32-bit store (mov.l, movca.l,
 * fmov single / pair) of a watched word as event store_w (a = value, b = address): where a NaN pattern is written.
 * EE reference (single precision fadd/fsub/fmul/fdiv/fmac/fsqrt/fcmp/ftrc, fipr/ftrv finiteness): every executed op is
 * recomputed twice from its operands, as the EE does it (exp-255 operands -> sign|Fmax, denormals -> 0, chop rounding,
 * x/0 -> sign-xor|Fmax, sqrt |x|, two-step madd, cvt.w saturating by sign) and as SH7750 hardware does it under the
 * port's FPSCR (RM=01, DN=1: denormal operands and results are zero, IEEE inf/NaN, fused fmac, ftrc NaN -> 0x80000000).
 * hw != ee -> d_nan (an operand had exponent 255), d_div (zero divisor), d_sqrt (negative), d_fma (fused vs two-step
 * madd), d_cmp,
 * d_cvt, d_vec (fipr/ftrv output not finite), d_den / d_rnd (denormal / plain operands: expected 0, self-check).
 * emu: flycast's result != the hardware model (denormal operands; informational). a = hw, b = ee (results / T / FPUL). */
#pragma once
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <unordered_map>
#include <cmath>
#include <xmmintrin.h>

namespace fpsem {
enum Ev { RES_INF = 1, RES_NAN, OPND_NAN, OPND_INF, OPND_DEN, DIV0, SQRT_NEG, CMP_NAN, CMP_INF, FTRC_OOR,
          LOAD_NAN, LOAD_INF, LOAD_DEN, RM_NEAR, DN_OFF, PR1, FSRRA, EXEC, STORE_W,
          D_NAN, D_DEN, D_FMA, D_RND, D_DIV, D_SQRT, D_CMP, D_CVT, D_VEC, EMU, NEV };
static const char *const NAME[NEV] = { "", "res_inf", "res_nan", "opnd_nan", "opnd_inf", "opnd_den", "div0", "sqrt_neg",
    "cmp_nan", "cmp_inf", "ftrc_oor", "load_nan", "load_inf", "load_den", "rm_near", "dn_off", "pr1", "fsrra", "exec",
    "store_w", "d_nan", "d_den", "d_fma", "d_rnd", "d_div", "d_sqrt", "d_cmp", "d_cvt", "d_vec", "emu" };
struct Rec { unsigned long long n; unsigned a, b, c; };
static std::unordered_map<unsigned long long, Rec> tab;
static unsigned long long tot[NEV], nfp, narith;
static const char *out = getenv("FPSEM_OUT");
static bool on = out != nullptr;
static float fr0[16]; static unsigned pc0, fpul0, fpscr0, rm0, r00, pr0;
static unsigned W[8]; static int nw;
static int parse_watch() {
    const char *w = getenv("FPSEM_WATCH"); if (!w || !out) return 0;
    while (*w && nw < 8) { char *e; W[nw++] = (unsigned)strtoul(w, &e, 16); if (e == w) break; w = *e ? e + 1 : e; }
    return nw;
}
static bool watch = parse_watch() > 0;
static time_t last;

static inline unsigned U(float f) { unsigned u; memcpy(&u, &f, 4); return u; }
static inline bool nan_(unsigned u) { return (u & 0x7F800000u) == 0x7F800000u && (u & 0x7FFFFFu); }
static inline bool inf_(unsigned u) { return (u & 0x7FFFFFFFu) == 0x7F800000u; }
static inline bool den_(unsigned u) { return !(u & 0x7F800000u) && (u & 0x7FFFFFu); }
static inline bool fin_(unsigned u) { return (u & 0x7F800000u) != 0x7F800000u; }

static void dump() {
    if (!out) return;
    char tmp[4096]; snprintf(tmp, sizeof tmp, "%s.tmp", out);
    FILE *f = fopen(tmp, "w"); if (!f) return;
    fprintf(f, "# fpsem: fp_ops %llu arith %llu\n", nfp, narith);
    for (int k = 1; k < NEV; k++) fprintf(f, "# total %s %llu\n", NAME[k], tot[k]);
    for (auto &e : tab) fprintf(f, "%08x\t%s\t%llu\t%08x\t%08x\t%08x\n", (unsigned)(e.first >> 8), NAME[e.first & 0xFF], e.second.n,
                                e.second.a, e.second.b, e.second.c);
    fclose(f); rename(tmp, out);
}
static void at_exit() { dump(); }
static inline void ev(int k, unsigned a, unsigned b) {
    tot[k]++;
    Rec &r = tab[(unsigned long long)pc0 << 8 | k];
    if (!r.n++) { r.a = a; r.b = b; r.c = pr0; }
}
template <class C> static inline void pre(C *ctx, unsigned op) {
    static bool reg = (atexit(at_exit), fprintf(stderr, "fpsem: probe active (interpreter), table -> %s\n", out), true); (void)reg;
    pc0 = ctx->pc - 2; memcpy(fr0, ctx->fr, 64); fpul0 = ctx->fpul; fpscr0 = ctx->fpscr.full;
    rm0 = ctx->r[(op >> 4) & 15]; r00 = ctx->r[0]; pr0 = ctx->pr;
}
static inline bool watched(unsigned v) { for (int i = 0; i < nw; i++) if (W[i] == v) return true; return false; }
template <class C> static inline void st(C *ctx, unsigned op) {   // before the opcode runs: 32-bit stores of a watched word
    const unsigned n = (op >> 8) & 15, m = (op >> 4) & 15; unsigned v, a;
    switch (op >> 12) {
    case 0x0: if ((op & 15) == 6) { v = ctx->r[m]; a = ctx->r[0] + ctx->r[n]; break; }
              if ((op & 0xFF) == 0xC3) { v = ctx->r[0]; a = ctx->r[n]; break; } return;
    case 0x1: v = ctx->r[m]; a = ctx->r[n] + (op & 15) * 4; break;
    case 0x2: if ((op & 15) == 2) { v = ctx->r[m]; a = ctx->r[n]; break; }
              if ((op & 15) == 6) { v = ctx->r[m]; a = ctx->r[n] - 4; break; } return;
    case 0xC: if ((op & 0xF00) == 0x200) { v = ctx->r[0]; a = ctx->gbr + (op & 0xFF) * 4; break; } return;
    case 0xF: {
        const unsigned lo = op & 15; if (lo != 0xA && lo != 0xB && lo != 7) return;
        const bool sz = ctx->fpscr.full & (1u << 20);
        unsigned base = lo == 0xA ? ctx->r[n] : lo == 0xB ? ctx->r[n] - (sz ? 8 : 4) : ctx->r[0] + ctx->r[n];
        if (!sz) { v = U(ctx->fr[m]); a = base; break; }
        const float *p = (m & 1) ? &ctx->xf[m & 14] : &ctx->fr[m & 14];
        for (int h = 0; h < 2; h++) if (watched(U(p[h]))) { pc0 = ctx->pc - 2; pr0 = ctx->pr; ev(STORE_W, U(p[h]), base + 4 * h); }
        return; }
    default: return;
    }
    if (watched(v)) { pc0 = ctx->pc - 2; pr0 = ctx->pr; ev(STORE_W, v, a); }
}
static inline void opnd(unsigned u) {
    if (nan_(u)) ev(OPND_NAN, u, 0); else if (inf_(u)) ev(OPND_INF, u, 0); else if (den_(u)) ev(OPND_DEN, u, 0);
}
template <class C> static inline void arith(C *ctx, const unsigned *in, int nin, unsigned res) {
    narith++;
    bool anynan = false, allfin = true;
    for (int i = 0; i < nin; i++) { opnd(in[i]); anynan |= nan_(in[i]); allfin &= fin_(in[i]); }
    if (nan_(res) && !anynan) ev(RES_NAN, in[0], nin > 1 ? in[1] : 0);
    else if (inf_(res) && allfin) ev(RES_INF, in[0], nin > 1 ? in[1] : 0);
    if ((fpscr0 & 3) != 1) ev(RM_NEAR, fpscr0, 0);
    if (!(fpscr0 & (1u << 18))) ev(DN_OFF, fpscr0, 0);
    (void)ctx;
}

// ---- EE / SH7750 reference (host SSE, round toward zero, no FTZ/DAZ: flushes are explicit)
static inline float Fl(unsigned u) { float f; memcpy(&f, &u, 4); return f; }
static inline unsigned ee_in(unsigned u) {
    if ((u & 0x7F800000u) == 0x7F800000u) return (u & 0x80000000u) | 0x7F7FFFFFu;
    return (u & 0x7F800000u) ? u : (u & 0x80000000u);
}
static inline unsigned hw_in(unsigned u) { return (u & 0x7F800000u) ? u : (u & 0x80000000u); }   // DN=1
static inline bool e255(unsigned u) { return (u & 0x7F800000u) == 0x7F800000u; }
#define FPSEM_BAR(x) asm volatile("" : "+x"(x))
struct RZ { unsigned s; RZ() { s = _mm_getcsr(); _mm_setcsr(0x1F80u | (3u << 13)); } ~RZ() { _mm_setcsr(s); } };
static inline unsigned bin(int k, unsigned x, unsigned y) {   // 0 add (x+y) 1 sub (x-y) 2 mul 3 div (x/y)
    float a = Fl(x), b = Fl(y), r; FPSEM_BAR(a); FPSEM_BAR(b);
    r = k == 0 ? a + b : k == 1 ? a - b : k == 2 ? a * b : a / b; FPSEM_BAR(r); return U(r);
}
static inline unsigned ee_bin(int k, unsigned a, unsigned b) {
    a = ee_in(a); b = ee_in(b);
    if (k == 3 && !(b & 0x7F800000u)) return ((a ^ b) & 0x80000000u) | 0x7F7FFFFFu;
    return ee_in(bin(k, a, b));
}
static inline unsigned hw_bin(int k, unsigned a, unsigned b) { return hw_in(bin(k, hw_in(a), hw_in(b))); }
static inline bool same(unsigned x, unsigned y) { return x == y || (nan_(x) && nan_(y)); }
template <class C> static void ref(C *ctx, unsigned op, unsigned n, unsigned m, unsigned lo, unsigned sub) {
    RZ rz;
    const unsigned a = U(fr0[n]), b = U(fr0[m]);
    unsigned hw, ee, got; int cls;
    const bool any255 = lo == 0xE ? (e255(a) || e255(b) || e255(U(fr0[0]))) : (lo == 0xD ? e255(a) : (e255(a) || e255(b)));
    const bool anyden = lo == 0xE ? (den_(a) || den_(b) || den_(U(fr0[0]))) : (lo == 0xD ? den_(a) : (den_(a) || den_(b)));
    if (lo <= 3) {   // fadd fsub fmul fdiv: FRn op FRm
        const int k = lo; hw = hw_bin(k, a, b); ee = ee_bin(k, a, b); got = U(ctx->fr[n]);
        cls = any255 ? D_NAN : (k == 3 && !(b & 0x7F800000u)) ? D_DIV : anyden ? D_DEN : D_RND;
    } else if (lo == 4 || lo == 5) {   // fcmp/eq, fcmp/gt (T = FRn > FRm)
        float ha = Fl(hw_in(a)), hb = Fl(hw_in(b)), ea = Fl(ee_in(a)), eb = Fl(ee_in(b));
        FPSEM_BAR(ha); FPSEM_BAR(hb); FPSEM_BAR(ea); FPSEM_BAR(eb);
        hw = lo == 4 ? ha == hb : ha > hb; ee = lo == 4 ? ea == eb : ea > eb; got = ctx->sr.T; cls = D_CMP;
    } else if (lo == 0xE) {   // fmac: FRn = FR0 * FRm + FRn
        const unsigned z = U(fr0[0]);
        float x = Fl(hw_in(z)), y = Fl(hw_in(b)), w = Fl(hw_in(a)); FPSEM_BAR(x); FPSEM_BAR(y); FPSEM_BAR(w);
        float r = fmaf(x, y, w); FPSEM_BAR(r); hw = hw_in(U(r));
        ee = ee_in(bin(0, ee_bin(2, z, b), ee_in(a))); got = U(ctx->fr[n]);
        cls = any255 ? D_NAN : anyden ? D_DEN : D_FMA;
    } else if (sub == 6) {   // fsqrt
        float x = Fl(hw_in(a)); FPSEM_BAR(x); float r = sqrtf(x); FPSEM_BAR(r); hw = hw_in(U(r));
        float e = fabsf(Fl(ee_in(a))); FPSEM_BAR(e); float q = sqrtf(e); FPSEM_BAR(q); ee = ee_in(U(q));
        got = U(ctx->fr[n]); cls = any255 ? D_NAN : anyden ? D_DEN : (a >> 31) && (a & 0x7FFFFFFFu) ? D_SQRT : D_RND;
    } else if (sub == 3) {   // ftrc FRn -> FPUL
        const unsigned h = hw_in(a); const float hf = Fl(h);
        hw = nan_(h) ? 0x80000000u : hf >= 2147483648.0f ? 0x7FFFFFFFu : hf < -2147483648.0f ? 0x80000000u : (unsigned)(int)hf;
        const unsigned e = ee_in(a); const float ef = Fl(e);
        ee = ((e >> 23) & 0xFF) >= 158 ? ((e & 0x80000000u) ? 0x80000000u : 0x7FFFFFFFu) : (unsigned)(int)ef;
        got = ctx->fpul; cls = D_CVT;
    } else if (sub == 0xE || sub == 0xF) {   // fipr / ftrv: the EE (VU0) never yields inf/NaN
        const unsigned vn = (op >> 10) & 3; bool fin = true;
        if (sub == 0xE) fin = fin_(U(ctx->fr[vn * 4 + 3]));
        else for (int i = 0; i < 4; i++) fin &= fin_(U(ctx->fr[vn * 4 + i]));
        if (!fin) ev(D_VEC, U(ctx->fr[vn * 4 + (sub == 0xE ? 3 : 0)]), 0);
        return;
    } else return;
    if (!same(hw, ee)) ev(cls, hw, ee);
    if (!same(hw, got)) ev(EMU, got, hw);
}
template <class C> static inline void post(C *ctx, unsigned op) {
    nfp++;
    if ((nfp & 0xFFF) == 0) { time_t t = time(nullptr); if (t - last >= 2) { last = t; dump(); } }   // the frontend leaves with _exit
    const unsigned n = (op >> 8) & 15, m = (op >> 4) & 15, lo = op & 15;
    const bool pr = fpscr0 & (1u << 19), sz = fpscr0 & (1u << 20);
    if (lo <= 5 || lo == 0xE) {   // fadd fsub fmul fdiv fcmp/eq fcmp/gt fmac
        ev(EXEC, op, 0);
        if (pr) { if (lo != 4 && lo != 5) ev(PR1, op, 0); return; }
        ref(ctx, op, n, m, lo, 0);
        unsigned a = U(fr0[n]), b = U(fr0[m]);
        if (lo == 4 || lo == 5) {
            if (nan_(a) || nan_(b)) ev(CMP_NAN, a, b); else if (inf_(a) || inf_(b)) ev(CMP_INF, a, b);
            return;
        }
        if (lo == 3 && !(b & 0x7F800000u)) ev(DIV0, a, b);
        if (lo == 0xE) { unsigned in[3] = { U(fr0[0]), b, a }; arith(ctx, in, 3, U(ctx->fr[n])); return; }
        unsigned in[2] = { a, b }; arith(ctx, in, 2, U(ctx->fr[n])); return;
    }
    if (lo >= 6 && lo <= 0xC) {   // fmov: loads 6 (@(R0,Rm)), 8 (@Rm), 9 (@Rm+); C = reg move
        if ((lo == 6 || lo == 8 || lo == 9) && !sz) {
            unsigned u = U(ctx->fr[n]), ad = lo == 6 ? r00 + rm0 : rm0;
            if (nan_(u)) ev(LOAD_NAN, u, ad); else if (inf_(u)) ev(LOAD_INF, u, ad); else if (den_(u)) ev(LOAD_DEN, u, ad);
        }
        return;
    }
    if (lo != 0xD) return;
    { const unsigned s = (op >> 4) & 15; if (s == 2 || s == 3 || s == 6 || s == 7 || s == 0xA || s == 0xB || s == 0xE || (s == 0xF && (op & 0x3FF) == 0x1FD)) ev(EXEC, op, 0); }
    if (!pr) { const unsigned s2 = (op >> 4) & 15; if (s2 == 3 || s2 == 6 || s2 == 0xE || (s2 == 0xF && (op & 0x3FF) == 0x1FD)) ref(ctx, op, n, m, lo, s2); }
    switch ((op >> 4) & 15) {
    case 0x0: { unsigned u = U(ctx->fr[n]);   // fsts FPUL,FRn (lds Rm,FPUL; fsts = the mtc1 path)
        if (nan_(u)) ev(LOAD_NAN, u, 0); else if (inf_(u)) ev(LOAD_INF, u, 0); else if (den_(u)) ev(LOAD_DEN, u, 0); return; }
    case 0x2: if (!pr) { unsigned in[1] = { fpul0 }; narith++; (void)in; } return;   // float FPUL,FRn: exact or rounded int
    case 0x3: if (!pr) { unsigned u = U(fr0[n]);   // ftrc FRm,FPUL (FRm in the n field)
        float f = fr0[n]; if (nan_(u) || inf_(u) || f >= 2147483648.0f || f < -2147483648.0f) ev(FTRC_OOR, u, ctx->fpul); } return;
    case 0x6: if (!pr) { unsigned a = U(fr0[n]); if ((a & 0x80000000u) && (a & 0x7FFFFFFFu)) ev(SQRT_NEG, a, 0);
        unsigned in[1] = { a }; arith(ctx, in, 1, U(ctx->fr[n])); } else ev(PR1, op, 0); return;
    case 0x7: { unsigned a = U(fr0[n]); ev(FSRRA, a, U(ctx->fr[n])); unsigned in[1] = { a }; arith(ctx, in, 1, U(ctx->fr[n])); return; }
    case 0xE: if (!pr) {   // fipr FVm,FVn -> FR[n*4+3]
        unsigned vn = (op >> 10) & 3, vm = (op >> 8) & 3, in[8];
        for (int i = 0; i < 4; i++) { in[i] = U(fr0[vn * 4 + i]); in[4 + i] = U(fr0[vm * 4 + i]); }
        arith(ctx, in, 8, U(ctx->fr[vn * 4 + 3])); } return;
    case 0xF: if (!pr && (op & 0x3FF) == 0x1FD) {   // ftrv XMTRX,FVn
        unsigned vn = (op >> 10) & 3, in[20];
        for (int i = 0; i < 4; i++) in[i] = U(fr0[vn * 4 + i]);
        for (int i = 0; i < 16; i++) in[4 + i] = U(ctx->xf[i]);
        unsigned worst = U(ctx->fr[vn * 4]);
        for (int i = 0; i < 4; i++) { unsigned r = U(ctx->fr[vn * 4 + i]); if (!fin_(r)) worst = r; }
        arith(ctx, in, 20, worst); } return;
    case 0xA: case 0xB: ev(PR1, op, 0); return;   // fcnvsd / fcnvds
    default: return;
    }
}
}  // namespace fpsem
