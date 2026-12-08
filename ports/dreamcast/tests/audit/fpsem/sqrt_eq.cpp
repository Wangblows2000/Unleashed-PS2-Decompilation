// Inline FSQRT vs newlib sqrtf, bit for bit, on the inputs translated code passes (docs/ABI_AUDIT.md section 17).
// mips2c emits sqrtf(fabsf(x)) for sqrt.s / vsqrt and inside dc_ee_rsqrtf. With -fno-math-errno GCC inlines FSQRT; without
// it the call reaches newlib's software __ieee754_sqrtf. This program runs the LINKED newlib machine code (bytes extracted
// from the game ELF by tests/audit/fpsem/run.py) on a small SH-4 interpreter (only the opcodes that function uses; any
// other opcode fails the run) under the port's FPSCR (RM=01 round to zero, DN=1), and compares it with SH7750 FSQRT
// (IEEE 754 correctly rounded in the current mode, a denormal operand read as zero under DN=1) and with the EE (sqrt of
// |x|, exp-255 operand -> +-Fmax, denormal -> 0, chop).
// usage: sqrt_eq CODEFILE [full]   (CODEFILE: "code BASE w0 w1 ..." then "word ADDR VALUE" lines, all hex)
//   default: every mantissa of two binades (both exponent parities: sqrt(4x) = 2 sqrt(x), so they cover every mantissa
//   path), 4,098 mantissas of every other exponent, sampled denormals, specials, negated inputs through fabsf.
//   full: every non-negative pattern 0x00000000..0x7FFFFFFF.
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <cfenv>
#include <map>
#include <vector>
#include <xmmintrin.h>

static uint32_t BASE; static std::vector<uint16_t> CODE; static std::map<uint32_t, uint32_t> DATA;
static uint32_t U(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float F(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static bool den(uint32_t u) { return !(u & 0x7F800000u) && (u & 0x7FFFFFu); }
static uint32_t dn(uint32_t u) { return den(u) ? u & 0x80000000u : u; }   // FPSCR.DN=1: denormal operand / result -> 0
static uint32_t r32(uint32_t a) {
    if (a >= BASE && a + 4 <= BASE + 2 * CODE.size()) { uint32_t i = (a - BASE) / 2; return CODE[i] | (uint32_t)CODE[i + 1] << 16; }
    auto it = DATA.find(a); if (it != DATA.end()) return it->second;
    fprintf(stderr, "sqrt_eq: read of unmapped %08x\n", a); exit(2);
}

struct Cpu { uint32_t r[16], fr[16], fpul, T, pc; };
static int bad_op;
// run from BASE with fr5 = x (first float argument, little-endian SH ABI) to rts; result fr0
static uint32_t run(uint32_t x) {
    Cpu c; memset(&c, 0, sizeof c); c.fr[5] = x; c.pc = BASE;
    int target = -1, steps = 0;   // pending delayed branch
    bool ret = false;
    for (;;) {
        if (++steps > 2000) { bad_op = 0xFFFF; return 0; }
        uint32_t pc = c.pc; uint32_t idx = (pc - BASE) / 2;
        if (pc < BASE || idx >= CODE.size()) { bad_op = 0xFFFE; return 0; }
        uint16_t op = CODE[idx]; int n = op >> 8 & 15, m = op >> 4 & 15; uint32_t *R = c.r;
        int8_t i8 = (int8_t)(op & 0xFF); int nxt = pc + 2; int br = -1; bool delayed = false, rts = false;
        auto f = [&](int k) { return F(dn(c.fr[k])); };
        auto setf = [&](int k, float v) { c.fr[k] = dn(U(v)); };
        switch (op >> 12) {
        case 0x0:
            if (op == 0x0009) break;                                       // nop
            if (op == 0x000B) { rts = true; delayed = true; break; }        // rts
            if ((op & 0xFF) == 0x5A) { R[n] = c.fpul; break; }              // sts fpul,Rn
            bad_op = op; return 0;
        case 0x2:
            if ((op & 15) == 9) { R[n] &= R[m]; break; }                    // and
            if ((op & 15) == 8) { c.T = (R[n] & R[m]) == 0; break; }        // tst
            if ((op & 15) == 0xB) { R[n] |= R[m]; break; }                  // or
            bad_op = op; return 0;
        case 0x3:
            switch (op & 15) {
            case 6: c.T = R[n] > R[m]; break;                               // cmp/hi
            case 7: c.T = (int32_t)R[n] > (int32_t)R[m]; break;             // cmp/gt
            case 8: R[n] -= R[m]; break;                                    // sub
            case 0xC: R[n] += R[m]; break;                                  // add
            default: bad_op = op; return 0;
            }
            break;
        case 0x4:
            switch (op & 0xFF) {
            case 0x11: c.T = (int32_t)R[n] >= 0; break;                     // cmp/pz
            case 0x21: c.T = R[n] & 1; R[n] = (uint32_t)((int32_t)R[n] >> 1); break;   // shar
            case 0x01: c.T = R[n] & 1; R[n] >>= 1; break;                   // shlr
            case 0x10: R[n]--; c.T = R[n] == 0; break;                      // dt
            case 0x5A: c.fpul = R[n]; break;                                // lds Rn,fpul
            default:
                if ((op & 15) == 0xC) {                                     // shad Rm,Rn
                    int32_t s = (int32_t)R[m];
                    if (s >= 0) R[n] <<= (s & 31);
                    else if ((s & 31) == 0) R[n] = (int32_t)R[n] < 0 ? 0xFFFFFFFFu : 0;
                    else R[n] = (uint32_t)((int32_t)R[n] >> ((~s & 31) + 1));
                    break;
                }
                if ((op & 15) == 0xD) {                                     // shld Rm,Rn
                    int32_t s = (int32_t)R[m];
                    if (s >= 0) R[n] <<= (s & 31);
                    else if ((s & 31) == 0) R[n] = 0;
                    else R[n] >>= ((~s & 31) + 1);
                    break;
                }
                bad_op = op; return 0;
            }
            break;
        case 0x6:
            if ((op & 15) == 3) { R[n] = R[m]; break; }                     // mov
            if ((op & 15) == 0xB) { R[n] = -R[m]; break; }                  // neg
            bad_op = op; return 0;
        case 0x7: R[n] += (uint32_t)(int32_t)i8; break;                     // add #imm
        case 0x8:
            switch (n) {
            case 9: if (c.T) br = pc + 4 + i8 * 2; break;                   // bt
            case 0xB: if (!c.T) br = pc + 4 + i8 * 2; break;                // bf
            case 0xD: delayed = true; if (c.T) br = pc + 4 + i8 * 2; break; // bt/s
            case 0xF: delayed = true; if (!c.T) br = pc + 4 + i8 * 2; break;// bf/s
            default: bad_op = op; return 0;
            }
            break;
        case 0xA: { int d = op & 0xFFF; if (d & 0x800) d -= 0x1000; br = pc + 4 + d * 2; delayed = true; break; }   // bra
        case 0xC: if ((op >> 8) == 0xC8) { c.T = (R[0] & (op & 0xFF)) == 0; break; } bad_op = op; return 0;      // tst #imm,r0
        case 0xD: R[n] = r32(((pc + 4) & ~3u) + (op & 0xFF) * 4); break;    // mov.l @(disp,pc),Rn
        case 0xE: R[n] = (uint32_t)(int32_t)i8; break;                      // mov #imm
        case 0xF:
            switch (op & 15) {
            case 0x0: setf(n, f(n) + f(m)); break;                          // fadd
            case 0x1: setf(n, f(n) - f(m)); break;                          // fsub
            case 0x3: setf(n, f(n) / f(m)); break;                          // fdiv
            case 0x4: c.T = f(n) == f(m); break;                            // fcmp/eq
            case 0x5: c.T = f(n) > f(m); break;                             // fcmp/gt
            case 0x8: c.fr[n] = r32(R[m]); break;                           // fmov.s @Rm,FRn
            case 0xC: c.fr[n] = c.fr[m]; break;                             // fmov FRm,FRn
            case 0xE: setf(n, fmaf(f(0), f(m), f(n))); break;               // fmac FR0,FRm,FRn
            case 0xD:
                if (m == 1) { c.fpul = c.fr[n]; break; }                    // flds FRn,fpul (n field = source)
                if (m == 0) { c.fr[n] = c.fpul; break; }                    // fsts fpul,FRn
                bad_op = op; return 0;
            default: bad_op = op; return 0;
            }
            break;
        default: bad_op = op; return 0;
        }
        if (delayed) {   // execute the slot, then branch / return
            if (ret) { bad_op = 0xFFFD; return 0; }
            c.pc = nxt; target = br; ret = rts;
            continue;
        }
        if (target != -1 || ret) {   // this was a delay slot
            if (ret) return c.fr[0];
            c.pc = (uint32_t)target; target = -1; continue;
        }
        c.pc = br != -1 ? (uint32_t)br : nxt;
        (void)target;
    }
}
// the delayed-branch bookkeeping above: a not-taken bt/s / bf/s leaves br = -1, so its slot falls through to pc + 4
static uint32_t run_entry(uint32_t x) { return run(x); }

static uint32_t fsqrt_hw(uint32_t x) {   // SH7750 FSQRT, FPSCR RM=01 DN=1 (operand already non-negative: fabsf)
    x = dn(x); if ((x & 0x7F800000u) == 0x7F800000u) return (x & 0x7FFFFFu) ? (x | 0x00400000u) : x;
    volatile float v = F(x); return dn(U(sqrtf(v)));
}
static uint32_t ee_sqrt(uint32_t x) {    // EE SQRT.S: sqrt(|x|), exp 255 -> Fmax, denormal -> 0, chop
    x &= 0x7FFFFFFFu; if ((x & 0x7F800000u) == 0x7F800000u) x = 0x7F7FFFFFu; x = dn(x);
    volatile float v = F(x); return U(sqrtf(v));
}
static bool isnan_u(uint32_t u) { return (u & 0x7F800000u) == 0x7F800000u && (u & 0x7FFFFFu); }

struct Cnt { unsigned long long n, eq, nan_both, den_diff, other; } C[4];   // 0 normal / zero / inf, 1 denormal, 2 NaN, 3 via fabsf of a negative
static uint32_t first_bad[4], first_bad_nl[4], first_bad_hw[4];
static void one(uint32_t raw) {
    uint32_t x = raw & 0x7FFFFFFFu;                      // sqrtf(fabsf(raw)): the call sees |raw|
    int k = (raw >> 31) ? 3 : isnan_u(x) ? 2 : den(x) ? 1 : 0;
    uint32_t a = run_entry(x), h = fsqrt_hw(x);
    if (bad_op) { fprintf(stderr, "sqrt_eq: unsupported opcode %04x (input %08x)\n", bad_op, x); exit(2); }
    Cnt &c = C[k]; c.n++;
    if (a == h) c.eq++;
    else if (isnan_u(a) && isnan_u(h)) c.nan_both++;
    else if (den(x) && h == 0 && h == ee_sqrt(x)) c.den_diff++;
    else { if (!c.other) { first_bad[k] = x; first_bad_nl[k] = a; first_bad_hw[k] = h; } c.other++; }
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: sqrt_eq CODEFILE [full]\n"); return 2; }
    FILE *fp = fopen(argv[1], "r"); if (!fp) { perror(argv[1]); return 2; }
    char w[32];
    while (fscanf(fp, "%31s", w) == 1) {
        if (!strcmp(w, "code")) { unsigned b; if (fscanf(fp, "%x", &b) != 1) return 2; BASE = b; }
        else if (!strcmp(w, "word")) { unsigned a, v; if (fscanf(fp, "%x %x", &a, &v) != 2) return 2; DATA[a] = v; }
        else CODE.push_back((uint16_t)strtoul(w, 0, 16));
    }
    fclose(fp);
    _mm_setcsr(0x1F80u);              // no FTZ / DAZ on the host: DN=1 is modelled explicitly (dn())
    fesetround(FE_TOWARDZERO);        // FPSCR.RM = 01
    bool full = argc > 2 && !strcmp(argv[2], "full");
    if (full) { for (uint64_t u = 0; u <= 0x7FFFFFFFu; u++) one((uint32_t)u); }
    else {
        for (uint32_t e = 126; e <= 127; e++) for (uint32_t mnt = 0; mnt < 0x800000u; mnt++) one(e << 23 | mnt);
        for (uint32_t e = 0; e <= 255; e++) {
            if (e == 126 || e == 127) continue;
            for (uint32_t mnt = 0; mnt < 0x800000u; mnt += 2048) { one(e << 23 | mnt); one(e << 23 | (mnt + 2047)); }
            one(e << 23 | 1); one(e << 23 | 0x7FFFFFu);
        }
        static const uint32_t neg[] = {0x80000000u, 0xBF800000u, 0x80000001u, 0x807FFFFFu, 0xC0800000u, 0xFF7FFFFFu,
                                       0xFF800000u, 0xFFB38A00u, 0xFFF38A00u, 0xFFFFFFFFu, 0xC2C80000u, 0xBDCCCCCDu};
        for (uint32_t u : neg) one(u);
        for (uint32_t u = 0x80800000u; u < 0xFF800000u; u += 0x00012345u) one(u);
    }
    const char *nm[4] = {"normal / zero / inf", "denormal", "NaN", "negative via fabsf"};
    unsigned long long tot = 0, other = 0;
    for (int k = 0; k < 4; k++) {
        printf("%-20s inputs %11llu  equal %11llu  both NaN %8llu  denormal: fsqrt 0 = EE, newlib sqrt %9llu  other %llu",
               nm[k], C[k].n, C[k].eq, C[k].nan_both, C[k].den_diff, C[k].other);
        if (C[k].other) printf("  (first %08x: newlib %08x, fsqrt %08x)", first_bad[k], first_bad_nl[k], first_bad_hw[k]);
        printf("\n"); tot += C[k].n; other += C[k].other;
    }
    // the newlib rounding step is a run-time float add of the globals one / tiny (not folded), so it follows FPSCR.RM:
    // under round-to-nearest it rounds to nearest (equal to FSQRT under RN), and it is not equal to FSQRT under RZ.
    unsigned long long rn_eq = 0, rn_vs_rz = 0, nrn = 65536;
    for (uint32_t mnt = 0; mnt < nrn; mnt++) {
        uint32_t x = 127u << 23 | mnt * 61u;
        fesetround(FE_TONEAREST); uint32_t a = run_entry(x), hn = fsqrt_hw(x);
        fesetround(FE_TOWARDZERO); uint32_t hz = fsqrt_hw(x);
        rn_eq += a == hn; rn_vs_rz += a != hz;
    }
    printf("rounding mode: under RN newlib == FSQRT(RN) for %llu / %llu; newlib(RN) != FSQRT(RZ) for %llu (the mode matters, "
           "both follow it)\n", rn_eq, nrn, rn_vs_rz);
    other += (rn_eq != nrn) + (rn_vs_rz == 0);
    printf("sqrt_eq: %llu inputs, %llu unexplained differences\n", tot, other);
    return other != 0;
}
