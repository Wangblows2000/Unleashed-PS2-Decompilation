/* Reference PS2 VU1 interpreter (TEST ONLY). See vu1ref.h for the modelled semantics. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <xmmintrin.h>
#include "vu1ref.h"

void vuref_fpu_mode(void) { _mm_setcsr((_mm_getcsr() & ~0x6000u) | 0x6000u | 0x8000u | 0x0040u); }

static inline float U2F(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static inline uint32_t F2U(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
#define MAXF_BITS 0x7F7FFFFFu
/* VU operand: exponent 0 -> signed zero, exponent 255 -> +-MAXF (counted: such bit patterns are integers/garbage in
 * float position; the translation computes IEEE inf/NaN there, a documented difference) */
unsigned vuref_nanop;
static inline float FI(uint32_t u) {
    uint32_t e = (u >> 23) & 255;
    if (!e) return U2F(u & 0x80000000u);
    if (e == 255) { vuref_nanop++; return U2F((u & 0x80000000u) | MAXF_BITS); }
    return U2F(u);
}
/* VU result: denormal -> signed zero, inf/NaN impossible under RZ with clamped inputs (clamped anyway) */
static inline uint32_t FO(float f) {
    uint32_t u = F2U(f), e = (u >> 23) & 255;
    if (!e) return u & 0x80000000u;
    if (e == 255) return (u & 0x80000000u) | MAXF_BITS;
    return u;
}
static inline int32_t smkey(uint32_t u) { return (u & 0x80000000u) ? (int32_t)(u ^ 0x7FFFFFFFu) : (int32_t)u; }

/* ------------------------------------------------------------------ decoder */
enum { U_BAD, U_NOP, U_ADD, U_SUB, U_MUL, U_MADD, U_MSUB, U_MAX, U_MINI, U_OPMULA, U_OPMSUB, U_ITOF, U_FTOI, U_ABS, U_CLIP };
enum { S_FT, S_BC, S_Q, S_I };
typedef struct { int op, acc, src2, bc, dest, ft, fs, fd, shift; } ud_t;
static const char *UN[] = { "?", "nop", "add", "sub", "mul", "madd", "msub", "max", "mini", "opmula", "opmsub", "itof", "ftoi", "abs", "clip" };

static ud_t udec(uint32_t w) {
    ud_t d; memset(&d, 0, sizeof d);
    d.dest = (w >> 21) & 15; d.ft = (w >> 16) & 31; d.fs = (w >> 11) & 31; d.fd = (w >> 6) & 31;
    unsigned o = w & 63;
    static const int bcops[7] = { U_ADD, U_SUB, U_MADD, U_MSUB, U_MAX, U_MINI, U_MUL };
    if ((o & 0x3C) == 0x3C) {
        unsigned x = ((w >> 6) & 31) * 4 + (w & 3);
        d.acc = 1;
        if (x < 0x10) { static const int a4[4] = { U_ADD, U_SUB, U_MADD, U_MSUB }; d.op = a4[x >> 2]; d.src2 = S_BC; d.bc = x & 3; }
        else if (x < 0x18) { static const int sh[4] = { 0, 4, 12, 15 }; d.op = x < 0x14 ? U_ITOF : U_FTOI; d.shift = sh[x & 3]; d.acc = 0; }
        else if (x < 0x1C) { d.op = U_MUL; d.src2 = S_BC; d.bc = x & 3; }
        else switch (x) {
            case 0x1C: d.op = U_MUL; d.src2 = S_Q; break;
            case 0x1D: d.op = U_ABS; d.acc = 0; break;
            case 0x1E: d.op = U_MUL; d.src2 = S_I; break;
            case 0x1F: d.op = U_CLIP; d.acc = 0; break;
            case 0x20: d.op = U_ADD; d.src2 = S_Q; break;
            case 0x21: d.op = U_MADD; d.src2 = S_Q; break;
            case 0x22: d.op = U_ADD; d.src2 = S_I; break;
            case 0x23: d.op = U_MADD; d.src2 = S_I; break;
            case 0x24: d.op = U_SUB; d.src2 = S_Q; break;
            case 0x25: d.op = U_MSUB; d.src2 = S_Q; break;
            case 0x26: d.op = U_SUB; d.src2 = S_I; break;
            case 0x27: d.op = U_MSUB; d.src2 = S_I; break;
            case 0x28: d.op = U_ADD; d.src2 = S_FT; break;
            case 0x29: d.op = U_MADD; d.src2 = S_FT; break;
            case 0x2A: d.op = U_MUL; d.src2 = S_FT; break;
            case 0x2C: d.op = U_SUB; d.src2 = S_FT; break;
            case 0x2D: d.op = U_MSUB; d.src2 = S_FT; break;
            case 0x2E: d.op = U_OPMULA; d.src2 = S_FT; break;
            case 0x2F: d.op = U_NOP; d.acc = 0; break;
            default: d.op = U_BAD; d.acc = 0; break;
        }
        return d;
    }
    if (o < 0x1C) { d.op = bcops[o >> 2]; d.src2 = S_BC; d.bc = o & 3; return d; }
    switch (o) {
        case 0x1C: d.op = U_MUL; d.src2 = S_Q; break;
        case 0x1D: d.op = U_MAX; d.src2 = S_I; break;
        case 0x1E: d.op = U_MUL; d.src2 = S_I; break;
        case 0x1F: d.op = U_MINI; d.src2 = S_I; break;
        case 0x20: d.op = U_ADD; d.src2 = S_Q; break;
        case 0x21: d.op = U_MADD; d.src2 = S_Q; break;
        case 0x22: d.op = U_ADD; d.src2 = S_I; break;
        case 0x23: d.op = U_MADD; d.src2 = S_I; break;
        case 0x24: d.op = U_SUB; d.src2 = S_Q; break;
        case 0x25: d.op = U_MSUB; d.src2 = S_Q; break;
        case 0x26: d.op = U_SUB; d.src2 = S_I; break;
        case 0x27: d.op = U_MSUB; d.src2 = S_I; break;
        case 0x28: d.op = U_ADD; break;
        case 0x29: d.op = U_MADD; break;
        case 0x2A: d.op = U_MUL; break;
        case 0x2B: d.op = U_MAX; break;
        case 0x2C: d.op = U_SUB; break;
        case 0x2D: d.op = U_MSUB; break;
        case 0x2E: d.op = U_OPMSUB; break;
        case 0x2F: d.op = U_MINI; break;
        default: d.op = U_BAD; break;
    }
    return d;
}

enum {
    L_BAD, L_NOP, L_LQ, L_SQ, L_LQI, L_SQI, L_LQD, L_SQD, L_ILW, L_ISW, L_ILWR, L_ISWR, L_IADDIU, L_ISUBIU, L_IADDI,
    L_IADD, L_ISUB, L_IAND, L_IOR, L_MOVE, L_MR32, L_DIV, L_SQRT, L_RSQRT, L_WAITQ, L_MTIR, L_MFIR, L_MFP, L_XTOP,
    L_XITOP, L_XGKICK, L_ESADD, L_ERSADD, L_ELENG, L_ERLENG, L_EATANXY, L_EATANXZ, L_ESUM, L_ESQRT, L_ERSQRT,
    L_ERCPR, L_WAITP, L_ESIN, L_EATAN, L_EEXP, L_FCEQ, L_FCSET, L_FCAND, L_FCOR, L_FCGET, L_FMEQ, L_FMAND, L_FMOR,
    L_FSX, L_RX, L_B, L_BAL, L_JR, L_JALR, L_IBEQ, L_IBNE, L_IBLTZ, L_IBGTZ, L_IBLEZ, L_IBGEZ, L_LOI
};
static const char *LN_[] = {
    "?", "nop", "lq", "sq", "lqi", "sqi", "lqd", "sqd", "ilw", "isw", "ilwr", "iswr", "iaddiu", "isubiu", "iaddi",
    "iadd", "isub", "iand", "ior", "move", "mr32", "div", "sqrt", "rsqrt", "waitq", "mtir", "mfir", "mfp", "xtop",
    "xitop", "xgkick", "esadd", "ersadd", "eleng", "erleng", "eatanxy", "eatanxz", "esum", "esqrt", "ersqrt",
    "ercpr", "waitp", "esin", "eatan", "eexp", "fceq", "fcset", "fcand", "fcor", "fcget", "fmeq", "fmand", "fmor",
    "fs*", "r*", "b", "bal", "jr", "jalr", "ibeq", "ibne", "ibltz", "ibgtz", "iblez", "ibgez", "loi" };
typedef struct { int op, dest, ft, fs, fd, fsf, ftf, imm; uint32_t w; } ld_t;

static int sx(uint32_t v, int bits) { v &= (1u << bits) - 1; return (v >> (bits - 1)) ? (int)v - (1 << bits) : (int)v; }

static ld_t ldec(uint32_t w) {
    ld_t d; memset(&d, 0, sizeof d);
    d.w = w; d.dest = (w >> 21) & 15; d.ft = (w >> 16) & 31; d.fs = (w >> 11) & 31; d.fd = (w >> 6) & 31;
    d.fsf = (w >> 21) & 3; d.ftf = (w >> 23) & 3;
    if (w >> 31) {
        if (((w >> 25) & 0x7F) != 0x40) { d.op = L_BAD; return d; }
        unsigned o = w & 63;
        if ((o & 0x3C) == 0x3C) {
            unsigned x = ((w >> 6) & 31) * 4 + (w & 3);
            switch (x) {
                case 0x30: d.op = (d.dest == 0 || d.ft == 0) ? L_NOP : L_MOVE; break;
                case 0x31: d.op = L_MR32; break;
                case 0x34: d.op = L_LQI; break; case 0x35: d.op = L_SQI; break;
                case 0x36: d.op = L_LQD; break; case 0x37: d.op = L_SQD; break;
                case 0x38: d.op = L_DIV; break; case 0x39: d.op = L_SQRT; break;
                case 0x3A: d.op = L_RSQRT; break; case 0x3B: d.op = L_WAITQ; break;
                case 0x3C: d.op = L_MTIR; break; case 0x3D: d.op = L_MFIR; break;
                case 0x3E: d.op = L_ILWR; break; case 0x3F: d.op = L_ISWR; break;
                case 0x40: case 0x41: case 0x42: case 0x43: d.op = L_RX; break;
                case 0x64: d.op = L_MFP; break;
                case 0x68: d.op = L_XTOP; break; case 0x69: d.op = L_XITOP; break;
                case 0x6C: d.op = L_XGKICK; break;
                case 0x70: d.op = L_ESADD; break; case 0x71: d.op = L_ERSADD; break;
                case 0x72: d.op = L_ELENG; break; case 0x73: d.op = L_ERLENG; break;
                case 0x74: d.op = L_EATANXY; break; case 0x75: d.op = L_EATANXZ; break;
                case 0x76: d.op = L_ESUM; break;
                case 0x78: d.op = L_ESQRT; break; case 0x79: d.op = L_ERSQRT; break;
                case 0x7A: d.op = L_ERCPR; break; case 0x7B: d.op = L_WAITP; break;
                case 0x7C: d.op = L_ESIN; break; case 0x7D: d.op = L_EATAN; break; case 0x7E: d.op = L_EEXP; break;
                default: d.op = L_BAD; break;
            }
            return d;
        }
        switch (o) {
            case 0x30: d.op = L_IADD; break; case 0x31: d.op = L_ISUB; break;
            case 0x32: d.op = L_IADDI; d.imm = sx(w >> 6, 5); break;
            case 0x34: d.op = L_IAND; break; case 0x35: d.op = L_IOR; break;
            default: d.op = L_BAD; break;
        }
        return d;
    }
    unsigned o = (w >> 25) & 0x7F;
    int imm11 = sx(w, 11);
    switch (o) {
        case 0x00: d.op = L_LQ; d.imm = imm11; break;
        case 0x01: d.op = L_SQ; d.imm = imm11; break;
        case 0x04: d.op = L_ILW; d.imm = imm11; break;
        case 0x05: d.op = L_ISW; d.imm = imm11; break;
        case 0x08: d.op = L_IADDIU; d.imm = (int)(((w >> 10) & 0x7800) | (w & 0x7FF)); break;
        case 0x09: d.op = L_ISUBIU; d.imm = (int)(((w >> 10) & 0x7800) | (w & 0x7FF)); break;
        case 0x10: d.op = L_FCEQ; d.imm = (int)(w & 0xFFFFFF); break;
        case 0x11: d.op = L_FCSET; d.imm = (int)(w & 0xFFFFFF); break;
        case 0x12: d.op = L_FCAND; d.imm = (int)(w & 0xFFFFFF); break;
        case 0x13: d.op = L_FCOR; d.imm = (int)(w & 0xFFFFFF); break;
        case 0x14: case 0x15: case 0x16: case 0x17: d.op = L_FSX; break;
        case 0x18: d.op = L_FMEQ; break;
        case 0x1A: d.op = L_FMAND; break;
        case 0x1B: d.op = L_FMOR; break;
        case 0x1C: d.op = L_FCGET; break;
        case 0x20: d.op = L_B; d.imm = imm11; break;
        case 0x21: d.op = L_BAL; d.imm = imm11; break;
        case 0x24: d.op = L_JR; break;
        case 0x25: d.op = L_JALR; break;
        case 0x28: d.op = L_IBEQ; d.imm = imm11; break;
        case 0x29: d.op = L_IBNE; d.imm = imm11; break;
        case 0x2C: d.op = L_IBLTZ; d.imm = imm11; break;
        case 0x2D: d.op = L_IBGTZ; d.imm = imm11; break;
        case 0x2E: d.op = L_IBLEZ; d.imm = imm11; break;
        case 0x2F: d.op = L_IBGEZ; d.imm = imm11; break;
        default: d.op = L_BAD; break;
    }
    return d;
}
static int is_branch(int op) { return op >= L_B && op <= L_IBGEZ; }

const char *vuref_dis(uint32_t lo, uint32_t up, char *buf, int n) {
    ud_t u = udec(up); ld_t l = (up >> 31) ? (ld_t){ .op = L_LOI, .w = lo } : ldec(lo);
    snprintf(buf, n, "%s%s.%x fd%d fs%d ft%d | %s.%x ft%d fs%d fd%d imm%d%s", UN[u.op], u.acc ? "A" : "", u.dest, u.fd, u.fs, u.ft,
             LN_[l.op], l.dest, l.ft, l.fs, l.fd, l.imm, (up >> 30) & 1 ? " [E]" : "");
    return buf;
}

/* ------------------------------------------------------------------ helpers */
uint32_t vuref_rd(vuref_t *v, unsigned a, unsigned c, int kind) {
    a &= 0x3FF;
    if (!v->minit[a][c]) { v->mem[a][c] = v->lazy ? v->lazy(v, a, c, kind) : 0; v->minit[a][c] = 1; }
    return v->mem[a][c];
}
static inline uint32_t VF(vuref_t *v, int r, int c) { return r ? v->vf[r][c] : (c == 3 ? 0x3F800000u : 0); }
static inline uint32_t VI(vuref_t *v, int r) { return r ? v->vi[r] & 0xFFFF : 0; }

void vuref_reset_pipe(vuref_t *v) {
    v->cyc = 0; memset(v->vfr, 0, sizeof v->vfr); memset(v->vir, 0, sizeof v->vir);
    v->nmacq = v->nclipq = 0; v->qbusy = v->pbusy = 0;
}

static uint32_t mac_lane(float r, double ex, int c) {
    uint32_t u = F2U(r), m = 0;
    if (u >> 31) m |= 0x10u << (3 - c);
    if (((u >> 23) & 255) == 0) {
        m |= 0x1u << (3 - c);
        if (ex != 0.0 && fabs(ex) < 1.17549435082228751e-38) m |= 0x100u << (3 - c);
    }
    if (fabs(ex) >= 3.40282366920938463e+38) m |= 0x1000u << (3 - c);
    return m;
}

static void land(vuref_t *v) {
    if (v->qbusy && v->qt <= v->cyc) { v->q = v->qv; v->qbusy = 0; }
    if (v->pbusy && v->pt <= v->cyc) { v->p = v->pv; v->pbusy = 0; }
    int k = 0;
    while (k < v->nmacq && v->macq[k].t <= v->cyc) v->mac = v->macq[k++].v;
    if (k) { memmove(v->macq, v->macq + k, (v->nmacq - k) * sizeof v->macq[0]); v->nmacq -= k; }
    k = 0;
    while (k < v->nclipq && v->clipq[k].t <= v->cyc) { v->clip = ((v->clip << 6) | v->clipq[k].v) & 0xFFFFFF; k++; }
    if (k) { memmove(v->clipq, v->clipq + k, (v->nclipq - k) * sizeof v->clipq[0]); v->nclipq -= k; }
}

static int lanemask_bit(int c) { return 8 >> c; }

/* registers read: returns stall cycles needed */
static int64_t need(vuref_t *v, int r, int mask) {
    int64_t t = 0;
    if (!r) return 0;
    for (int c = 0; c < 4; c++) if ((mask & lanemask_bit(c)) && v->vfr[r][c] > t) t = v->vfr[r][c];
    return t;
}
static int64_t needi(vuref_t *v, int r) { return r ? v->vir[r] : 0; }

static int64_t up_ready(vuref_t *v, const ud_t *u) {
    int64_t t = 0, x;
    switch (u->op) {
        case U_BAD: case U_NOP: return 0;
        case U_ITOF: case U_FTOI: case U_ABS: return need(v, u->fs, u->dest);
        case U_CLIP: t = need(v, u->fs, 0xE); x = need(v, u->ft, 0x1); return t > x ? t : x;
        case U_OPMULA: case U_OPMSUB: t = need(v, u->fs, 0xE); x = need(v, u->ft, 0xE); return t > x ? t : x;
        default:
            t = need(v, u->fs, u->dest);
            if (u->src2 == S_FT) x = need(v, u->ft, u->dest);
            else if (u->src2 == S_BC) x = need(v, u->ft, lanemask_bit(u->bc));
            else x = 0;
            return t > x ? t : x;
    }
}
static int64_t max64(int64_t a, int64_t b) { return a > b ? a : b; }
static int64_t lo_ready(vuref_t *v, const ld_t *l) {
    int rot;
    switch (l->op) {
        case L_LQ: case L_LQI: case L_LQD: case L_ILW: case L_ILWR: return needi(v, l->fs);
        case L_ISW: case L_ISWR: return max64(needi(v, l->fs), needi(v, l->ft));
        case L_SQ: case L_SQI: case L_SQD: return max64(need(v, l->fs, l->dest), needi(v, l->ft));
        case L_IADD: case L_ISUB: case L_IAND: case L_IOR: return max64(needi(v, l->fs), needi(v, l->ft));
        case L_IADDI: case L_IADDIU: case L_ISUBIU: case L_MFIR: case L_FMAND: case L_FMOR: case L_FMEQ:
        case L_XGKICK: case L_JR: case L_JALR: case L_IBLTZ: case L_IBGTZ: case L_IBLEZ: case L_IBGEZ: return needi(v, l->fs);
        case L_IBEQ: case L_IBNE: return max64(needi(v, l->fs), needi(v, l->ft));
        case L_MOVE: return need(v, l->fs, l->dest);
        case L_MR32: rot = (l->dest >> 1) | ((l->dest & 1) << 3); return need(v, l->fs, rot);   /* dest x reads y, ..., w reads x */
        case L_MTIR: return need(v, l->fs, lanemask_bit(l->fsf));
        case L_DIV: case L_RSQRT: return max64(need(v, l->fs, lanemask_bit(l->fsf)), need(v, l->ft, lanemask_bit(l->ftf)));
        case L_SQRT: return need(v, l->ft, lanemask_bit(l->ftf));
        case L_ESADD: case L_ERSADD: case L_ELENG: case L_ERLENG: return need(v, l->fs, 0xE);
        case L_EATANXY: return need(v, l->fs, 0xC);
        case L_EATANXZ: return need(v, l->fs, 0xA);
        case L_ESUM: return need(v, l->fs, 0xF);
        case L_ESQRT: case L_ERSQRT: case L_ERCPR: case L_ESIN: case L_EATAN: case L_EEXP: return need(v, l->fs, lanemask_bit(l->fsf));
        default: return 0;
    }
}
static int efu_lat(int op) {
    switch (op) {
        case L_ESADD: return 11; case L_ERSADD: return 18; case L_ELENG: return 24; case L_ERLENG: return 24;
        case L_EATANXY: case L_EATANXZ: case L_EATAN: return 54; case L_ESUM: return 12; case L_ESQRT: return 12;
        case L_ERSQRT: return 18; case L_ERCPR: return 12; case L_ESIN: return 29; case L_EEXP: return 44;
        default: return 0;
    }
}
static int is_efu(int op) { return efu_lat(op) != 0; }

static float vdiv(float a, float b) {
    if (b == 0.0f) return U2F(((F2U(a) ^ F2U(b)) & 0x80000000u) | MAXF_BITS);
    return U2F(FO(a / b));
}

/* ------------------------------------------------------------------ pair execution */
typedef struct { int vi_w; uint32_t vi_old; int flagop; int ilw; int kick_lo, kick_n; } prevst_t;

/* executes one pair; *br = 1 and *tgt for branches; returns 0, or VUREF_ILLEGAL */
static int pair(vuref_t *v, uint32_t pc, int *br, uint32_t *tgt, prevst_t *ps) {
    uint32_t lo = v->micro[pc][0], up = v->micro[pc][1];
    ud_t u = udec(up);
    ld_t l = (up >> 31) ? (ld_t){ .op = L_LOI, .w = lo } : ldec(lo);
    *br = 0;
    if (u.op == U_BAD || l.op == L_BAD || l.op == L_FSX || l.op == L_RX) v->hz_illegal++;
    /* ---- stalls */
    int64_t stall = 0;
    if (v->stalls) {
        int64_t t = max64(up_ready(v, &u), lo_ready(v, &l));
        if ((l.op == L_DIV || l.op == L_SQRT || l.op == L_RSQRT || l.op == L_WAITQ) && v->qbusy) t = max64(t, v->qt);
        if ((is_efu(l.op) || l.op == L_WAITP) && v->pbusy) t = max64(t, v->pt);
        if (t > v->cyc) { stall = t - v->cyc; v->cyc = t; v->stall_cycles += stall; }
    } else {
        if ((l.op == L_DIV || l.op == L_SQRT || l.op == L_RSQRT || l.op == L_WAITQ) && v->qbusy && v->qt > v->cyc) v->cyc = v->qt;
        if ((is_efu(l.op) || l.op == L_WAITP) && v->pbusy && v->pt > v->cyc) v->cyc = v->pt;
    }
    land(v);
    v->exec[pc] = 1; v->last_pc = pc;
    /* ---- upper: compute */
    float r[4] = { 0, 0, 0, 0 }; double ex[4] = { 0, 0, 0, 0 }; uint32_t rb[4] = { 0, 0, 0, 0 };
    int uw = 0, umask = 0, uacc = 0, umac = 0; uint32_t clipbits = 0; int uclip = 0;
    switch (u.op) {
        case U_BAD: case U_NOP: break;
        case U_ITOF: case U_FTOI: case U_ABS:
            uw = u.ft; umask = u.dest;
            for (int c = 0; c < 4; c++) if (u.dest & lanemask_bit(c)) {
                uint32_t a = VF(v, u.fs, c);
                if (u.op == U_ABS) rb[c] = a & 0x7FFFFFFFu;
                else if (u.op == U_ITOF) rb[c] = FO((float)(int32_t)a * U2F((uint32_t)(127 - u.shift) << 23));
                else {
                    float y = FI(a) * (float)(1u << u.shift); int32_t i;
                    if (y >= 2147483648.0f) i = 0x7FFFFFFF; else if (y <= -2147483648.0f) i = (int32_t)0x80000000u; else i = (int32_t)y;
                    rb[c] = (uint32_t)i;
                }
            }
            break;
        case U_CLIP: {
            float w = fabsf(FI(VF(v, u.ft, 3)));
            for (int k = 0; k < 3; k++) {
                float x = FI(VF(v, u.fs, k));
                clipbits |= (uint32_t)(x > w) << (2 * k);
                clipbits |= (uint32_t)(x < -w) << (2 * k + 1);
            }
            uclip = 1;
            break;
        }
        case U_OPMULA: case U_OPMSUB: {
            static const int pa[3][2] = { { 1, 2 }, { 2, 0 }, { 0, 1 } };
            umask = u.dest; umac = 1;
            if (u.op == U_OPMULA) uacc = 1; else uw = u.fd;
            for (int c = 0; c < 3; c++) if (u.dest & lanemask_bit(c)) {
                float a = FI(VF(v, u.fs, pa[c][0])), b = FI(VF(v, u.ft, pa[c][1]));
                float m = a * b;
                if (u.op == U_OPMULA) { r[c] = m; ex[c] = (double)a * b; }
                else { float acc = FI(v->acc[c]); m = FI(FO(m)); r[c] = acc - m; ex[c] = (double)acc - m; }
                rb[c] = FO(r[c]); r[c] = U2F(rb[c]);
            }
            if (u.dest & 1) v->hz_illegal++;          /* OPMULA/OPMSUB .w undefined */
            break;
        }
        default: {
            umask = u.dest;
            if (u.acc) uacc = 1; else uw = u.fd;
            if (u.op != U_MAX && u.op != U_MINI) umac = 1;
            for (int c = 0; c < 4; c++) if (u.dest & lanemask_bit(c)) {
                uint32_t ab = VF(v, u.fs, c), bb;
                switch (u.src2) {
                    case S_FT: bb = VF(v, u.ft, c); break;
                    case S_BC: bb = VF(v, u.ft, u.bc); break;
                    case S_Q: bb = v->q; break;
                    default: bb = v->i; break;
                }
                float a = FI(ab), b = FI(bb), acc = FI(v->acc[c]), m;
                switch (u.op) {
                    case U_ADD: r[c] = a + b; ex[c] = (double)a + b; break;
                    case U_SUB: r[c] = a - b; ex[c] = (double)a - b; break;
                    case U_MUL: r[c] = a * b; ex[c] = (double)a * b; break;
                    case U_MADD: m = FI(FO(a * b)); r[c] = acc + m; ex[c] = (double)acc + m; break;
                    case U_MSUB: m = FI(FO(a * b)); r[c] = acc - m; ex[c] = (double)acc - m; break;
                    case U_MAX: rb[c] = smkey(ab) > smkey(bb) ? ab : bb; continue;
                    case U_MINI: rb[c] = smkey(ab) < smkey(bb) ? ab : bb; continue;
                }
                rb[c] = FO(r[c]); r[c] = U2F(rb[c]);
            }
            break;
        }
    }
    uint32_t macv = 0;
    if (umac) for (int c = 0; c < 4; c++) if (umask & lanemask_bit(c)) macv |= mac_lane(r[c], ex[c], c);
    /* ---- lower: compute into pending writes */
    struct { int r, c; uint32_t x; } lvf[4]; int nlvf = 0;
    int lvi = -1; uint32_t lvix = 0; int lvi_lat = 1;
    int lvi2 = -1; uint32_t lvi2x = 0;               /* second VI write (LQI/SQI base increments go here) */
    struct { unsigned a, c; uint32_t x; } lm[4]; int nlm = 0;
    int newi = 0; uint32_t newiv = 0;
    int qiss = 0, piss = 0; uint32_t qres = 0, pres = 0;
    int kick = -1;
    uint32_t brvi_fs = VI(v, l.fs), brvi_ft = VI(v, l.ft);
    if (ps->vi_w > 0 && !ps->flagop && !ps->ilw && stall == 0 && is_branch(l.op)) {
        int used = 0;
        if (l.op == L_IBEQ || l.op == L_IBNE) { if (l.ft == ps->vi_w) { brvi_ft = ps->vi_old; used = 1; } }
        if (l.op != L_B && l.op != L_BAL && l.fs == ps->vi_w) { brvi_fs = ps->vi_old; used = 1; }
        if (used) v->hz_videlay++;
    }
    switch (l.op) {
        case L_LOI: newi = 1; newiv = l.w; break;
        case L_NOP: break;
        case L_LQ: case L_LQI: case L_LQD: {
            uint32_t b = VI(v, l.fs);
            if (l.op == L_LQD) b = (b - 1) & 0xFFFF;
            unsigned a = (b + (l.op == L_LQ ? l.imm : 0)) & 0x3FF;
            for (int c = 0; c < 4; c++) if (l.dest & lanemask_bit(c)) { uint32_t x = vuref_rd(v, a, c, 0); if (l.ft) { lvf[nlvf].r = l.ft; lvf[nlvf].c = c; lvf[nlvf++].x = x; } }
            if (l.op == L_LQI && l.fs) { lvi2 = l.fs; lvi2x = (VI(v, l.fs) + 1) & 0xFFFF; }
            if (l.op == L_LQD && l.fs) { lvi2 = l.fs; lvi2x = b; }
            break;
        }
        case L_SQ: case L_SQI: case L_SQD: {
            uint32_t b = VI(v, l.ft);
            if (l.op == L_SQD) b = (b - 1) & 0xFFFF;
            unsigned a = (b + (l.op == L_SQ ? l.imm : 0)) & 0x3FF;
            for (int c = 0; c < 4; c++) if (l.dest & lanemask_bit(c)) { lm[nlm].a = a; lm[nlm].c = c; lm[nlm++].x = VF(v, l.fs, c); }
            if (l.op == L_SQI && l.ft) { lvi2 = l.ft; lvi2x = (VI(v, l.ft) + 1) & 0xFFFF; }
            if (l.op == L_SQD && l.ft) { lvi2 = l.ft; lvi2x = b; }
            break;
        }
        case L_ILW: case L_ILWR: {
            unsigned a = (VI(v, l.fs) + (l.op == L_ILW ? l.imm : 0)) & 0x3FF;
            int c = 0; while (c < 3 && !(l.dest & lanemask_bit(c))) c++;
            uint32_t x = vuref_rd(v, a, c, 1);
            lvi = l.ft; lvix = x & 0xFFFF; lvi_lat = 4;
            break;
        }
        case L_ISW: case L_ISWR: {
            unsigned a = (VI(v, l.fs) + (l.op == L_ISW ? l.imm : 0)) & 0x3FF;
            for (int c = 0; c < 4; c++) if (l.dest & lanemask_bit(c)) { lm[nlm].a = a; lm[nlm].c = c; lm[nlm++].x = VI(v, l.ft); }
            break;
        }
        case L_IADDIU: lvi = l.ft; lvix = (VI(v, l.fs) + (uint32_t)l.imm) & 0xFFFF; break;
        case L_ISUBIU: lvi = l.ft; lvix = (VI(v, l.fs) - (uint32_t)l.imm) & 0xFFFF; break;
        case L_IADDI: lvi = l.ft; lvix = (VI(v, l.fs) + (uint32_t)l.imm) & 0xFFFF; break;
        case L_IADD: lvi = l.fd; lvix = (VI(v, l.fs) + VI(v, l.ft)) & 0xFFFF; break;
        case L_ISUB: lvi = l.fd; lvix = (VI(v, l.fs) - VI(v, l.ft)) & 0xFFFF; break;
        case L_IAND: lvi = l.fd; lvix = VI(v, l.fs) & VI(v, l.ft); break;
        case L_IOR: lvi = l.fd; lvix = VI(v, l.fs) | VI(v, l.ft); break;
        case L_MOVE: case L_MR32:
            for (int c = 0; c < 4; c++) if (l.dest & lanemask_bit(c)) { lvf[nlvf].r = l.ft; lvf[nlvf].c = c; lvf[nlvf++].x = VF(v, l.fs, l.op == L_MOVE ? c : (c + 1) & 3); }
            break;
        case L_MTIR: lvi = l.ft; lvix = VF(v, l.fs, l.fsf) & 0xFFFF; break;
        case L_MFIR:
            for (int c = 0; c < 4; c++) if (l.dest & lanemask_bit(c)) { lvf[nlvf].r = l.ft; lvf[nlvf].c = c; lvf[nlvf++].x = (uint32_t)(int32_t)(int16_t)VI(v, l.fs); }
            break;
        case L_MFP:
            for (int c = 0; c < 4; c++) if (l.dest & lanemask_bit(c)) { lvf[nlvf].r = l.ft; lvf[nlvf].c = c; lvf[nlvf++].x = v->p; }
            break;
        case L_DIV: qiss = 7; qres = F2U(vdiv(FI(VF(v, l.fs, l.fsf)), FI(VF(v, l.ft, l.ftf)))); break;
        case L_SQRT: qiss = 7; qres = FO(sqrtf(fabsf(FI(VF(v, l.ft, l.ftf))))); break;
        case L_RSQRT: {
            float a = FI(VF(v, l.fs, l.fsf)), b = sqrtf(fabsf(FI(VF(v, l.ft, l.ftf))));
            qiss = 13;
            if (b == 0.0f) qres = (F2U(a) & 0x80000000u) | MAXF_BITS;
            else qres = FO(a / b);
            break;
        }
        case L_WAITQ: case L_WAITP: break;
        case L_XTOP: lvi = l.ft; lvix = v->top & 0x3FF; break;
        case L_XITOP: lvi = l.ft; lvix = v->itop & 0x3FF; break;
        case L_XGKICK: kick = (int)(VI(v, l.fs) & 0x3FF); break;
        case L_ESADD: case L_ERSADD: case L_ELENG: case L_ERLENG: {
            float x = FI(VF(v, l.fs, 0)), y = FI(VF(v, l.fs, 1)), z = FI(VF(v, l.fs, 2));
            float s = FI(FO(FI(FO(x * x)) + FI(FO(y * y)))); s = FI(FO(s + FI(FO(z * z))));
            float res = l.op == L_ESADD ? s : l.op == L_ERSADD ? vdiv(1.0f, s) : l.op == L_ELENG ? sqrtf(s) : vdiv(1.0f, sqrtf(s));
            piss = efu_lat(l.op); pres = FO(res);
            break;
        }
        case L_ESUM: {
            float s = FI(VF(v, l.fs, 0)) + FI(VF(v, l.fs, 1)); s = FI(FO(s)) + FI(VF(v, l.fs, 2)); s = FI(FO(s)) + FI(VF(v, l.fs, 3));
            piss = efu_lat(l.op); pres = FO(s); break;
        }
        case L_ESQRT: piss = efu_lat(l.op); pres = FO(sqrtf(fabsf(FI(VF(v, l.fs, l.fsf))))); break;
        case L_ERSQRT: piss = efu_lat(l.op); pres = F2U(vdiv(1.0f, sqrtf(fabsf(FI(VF(v, l.fs, l.fsf)))))); break;
        case L_ERCPR: piss = efu_lat(l.op); pres = F2U(vdiv(1.0f, FI(VF(v, l.fs, l.fsf)))); break;
        case L_ESIN: piss = efu_lat(l.op); pres = FO(sinf(FI(VF(v, l.fs, l.fsf)))); break;
        case L_EATAN: piss = efu_lat(l.op); pres = FO(atanf(FI(VF(v, l.fs, l.fsf)))); break;
        case L_EEXP: piss = efu_lat(l.op); pres = FO(expf(-FI(VF(v, l.fs, l.fsf)))); break;
        case L_EATANXY: case L_EATANXZ: {
            float y = FI(VF(v, l.fs, l.op == L_EATANXY ? 1 : 2)), x = FI(VF(v, l.fs, 0));
            piss = efu_lat(l.op); pres = FO(x == 0.0f ? (y >= 0 ? 1.57079633f : -1.57079633f) : atanf(y / x)); break;
        }
        case L_FCEQ: lvi = 1; lvix = (v->clip & 0xFFFFFF) == (uint32_t)l.imm; break;
        case L_FCAND: lvi = 1; lvix = (v->clip & (uint32_t)l.imm) != 0; break;
        case L_FCOR: lvi = 1; lvix = ((v->clip | (uint32_t)l.imm) & 0xFFFFFF) == 0xFFFFFF; break;
        case L_FCGET: lvi = l.ft; lvix = v->clip & 0xFFF; break;
        case L_FCSET: v->hz_illegal++; break;
        case L_FMAND: lvi = l.ft; lvix = v->mac & VI(v, l.fs); break;
        case L_FMOR: lvi = l.ft; lvix = (v->mac | VI(v, l.fs)) & 0xFFFF; break;
        case L_FMEQ: lvi = l.ft; lvix = (v->mac & 0xFFFF) == VI(v, l.fs); break;
        case L_B: *br = 1; *tgt = (pc + 1 + l.imm) & 0x7FF; break;
        case L_BAL: *br = 1; *tgt = (pc + 1 + l.imm) & 0x7FF; lvi = l.ft; lvix = (pc + 2) & 0xFFFF; break;
        case L_JR: *br = 1; *tgt = brvi_fs & 0x7FF; if (l.fs && !(v->videf >> l.fs & 1)) { v->jr_entry++; v->jr_entry_tgt = *tgt; } break;
        case L_JALR: *br = 1; *tgt = brvi_fs & 0x7FF; lvi = l.ft; lvix = (pc + 2) & 0xFFFF; if (l.fs && !(v->videf >> l.fs & 1)) { v->jr_entry++; v->jr_entry_tgt = *tgt; } break;
        case L_IBEQ: case L_IBNE: case L_IBLTZ: case L_IBGTZ: case L_IBLEZ: case L_IBGEZ: {
            int16_t s = (int16_t)brvi_fs; int c;
            switch (l.op) {
                case L_IBEQ: c = brvi_ft == brvi_fs; break;
                case L_IBNE: c = brvi_ft != brvi_fs; break;
                case L_IBLTZ: c = s < 0; break;
                case L_IBGTZ: c = s > 0; break;
                case L_IBLEZ: c = s <= 0; break;
                default: c = s >= 0; break;
            }
            *br = 1; *tgt = c ? (pc + 1 + l.imm) & 0x7FF : (pc + 2) & 0x7FF;
            break;
        }
        default: break;
    }
    /* ---- commit: lower first, then upper */
    if (uw && nlvf) for (int k = 0; k < nlvf; k++) if (lvf[k].r == uw) v->hz_samewrite++;
    for (int k = 0; k < nlvf; k++) if (lvf[k].r) { v->vf[lvf[k].r][lvf[k].c] = lvf[k].x; v->vfr[lvf[k].r][lvf[k].c] = v->cyc + 1; }
    for (int k = 0; k < nlm; k++) {
        unsigned a = lm[k].a & 0x3FF;
        if (ps->kick_n && ((a - (unsigned)ps->kick_lo) & 0x3FF) < (unsigned)ps->kick_n) v->hz_kickwrite++;
        v->mem[a][lm[k].c] = lm[k].x; v->minit[a][lm[k].c] = 1;
    }
    prevst_t np = { 0, 0, 0, 0, 0, 0 };
    if (lvi2 > 0) v->videf |= 1u << lvi2;
    if (lvi > 0) v->videf |= 1u << lvi;
    if (lvi2 > 0) { np.vi_w = lvi2; np.vi_old = VI(v, lvi2); v->vi[lvi2] = lvi2x; v->vir[lvi2] = v->cyc + 1; }
    if (lvi > 0) {
        np.vi_w = lvi; np.vi_old = VI(v, lvi);
        np.flagop = l.op == L_FMAND || l.op == L_FMOR || l.op == L_FMEQ || l.op == L_FCAND || l.op == L_FCEQ || l.op == L_FCOR || l.op == L_FCGET;
        np.ilw = l.op == L_ILW || l.op == L_ILWR;
        v->vi[lvi] = lvix & 0xFFFF; v->vir[lvi] = v->cyc + lvi_lat;
    }
    if (qiss) { v->qv = qres; v->qt = v->cyc + qiss; v->qbusy = 1; }
    if (piss) { v->pv = pres; v->pt = v->cyc + piss; v->pbusy = 1; }
    if (uw) for (int c = 0; c < 4; c++) if (umask & lanemask_bit(c)) { v->vf[uw][c] = rb[c]; v->vfr[uw][c] = v->cyc + 4; }
    if (uacc) for (int c = 0; c < 4; c++) if (umask & lanemask_bit(c)) v->acc[c] = rb[c];
    if (umac) { if (v->nmacq < 16) { v->macq[v->nmacq].t = v->cyc + 4; v->macq[v->nmacq++].v = macv; } }
    if (uclip) { if (v->nclipq < 16) { v->clipq[v->nclipq].t = v->cyc + 4; v->clipq[v->nclipq++].v = clipbits; } }
    if (newi) v->i = newiv;
    if (kick >= 0) { np.kick_lo = kick; np.kick_n = v->kick ? (int)v->kick(v, (unsigned)kick) : 0; }
    *ps = np;
    if (v->trace) {
        char b[160];
        fprintf(stderr, "R %u vi", pc);
        for (int k = 1; k < 16; k++) fprintf(stderr, " %x", v->vi[k] & 0xFFFF);
        fprintf(stderr, "  | %s\n", vuref_dis(lo, up, b, sizeof b));
    }
    v->cyc++;
    return 0;
}

static void drain(vuref_t *v) {
    int64_t t = v->cyc;
    if (v->qbusy) t = max64(t, v->qt);
    if (v->pbusy) t = max64(t, v->pt);
    if (v->nmacq) t = max64(t, v->macq[v->nmacq - 1].t);
    if (v->nclipq) t = max64(t, v->clipq[v->nclipq - 1].t);
    v->cyc = t; land(v);
}

int vuref_run(vuref_t *v, uint32_t pc, int64_t maxcyc) {
    prevst_t ps = { 0, 0, 0, 0, 0, 0 };
    vuref_reset_pipe(v);
    pc &= 0x7FF;
    for (;;) {
        if (!v->mload[pc]) { drain(v); return (int)pc; }
        int br; uint32_t tgt;
        int e = (v->micro[pc][1] >> 30) & 1;
        pair(v, pc, &br, &tgt, &ps);
        if (br || e) {
            uint32_t ds = (pc + 1) & 0x7FF;
            if (e && br) v->hz_illegal++;
            if (!v->mload[ds]) { v->hz_unloaded_slot++; v->cyc++; }
            else {
                uint32_t dlo = v->micro[ds][0], dup = v->micro[ds][1];
                if (!(dup >> 31) && is_branch(ldec(dlo).op)) v->hz_brdelay++;
                int b2; uint32_t t2;
                pair(v, ds, &b2, &t2, &ps);
            }
            if (e) { v->tpc = (pc + 2) & 0x7FF; drain(v); return VUREF_END; }
            pc = tgt;
        } else pc = (pc + 1) & 0x7FF;
        if (v->cyc > maxcyc) { drain(v); return VUREF_CAP; }
    }
}
