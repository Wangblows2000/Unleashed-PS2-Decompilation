/* Dev-only EE float-semantics detector: see dc_fpu_ee.h and docs/ABI_AUDIT.md "EE float semantics".
 * EE results follow PCSX2 pcsx2/FPU.cpp (fpuDouble, checkOverflow, checkUnderflow, checkDivideByZero, SQRT_S, CVT_W):
 *   operands: exponent 0 -> signed zero, exponent 255 -> +-Fmax;  results: inf -> +-Fmax, denormal -> signed zero;
 *   x/0, 0/0 -> ((a ^ b) & sign) | Fmax;  sqrt: exponent-0 input -> +0, else sqrt(|x|);  cvt.w: |x| >= 2^31 saturates.
 * Native float math here runs with DN=1, the faulting context's RM and all enables off (KOS exception entry already
 * clears the enables; FR=1 there, so it never touches the interrupted register bank). */
#include "dc_fpu_ee.h"
#include <arch/irq.h>
#include <kos/dbgio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FPSCR_FR (1u << 21)
#define FPSCR_PR (1u << 19)
#define FPSCR_DN (1u << 18)
#define FPSCR_EN (0x1Fu << 7)
#define FPSCR_CAUSE (0x3Fu << 12)
#define SIGN 0x80000000u
#define FMAX 0x7F7FFFFFu
#define EXP 0x7F800000u

typedef union { uint32_t u; float f; } fu;
static uint32_t armed;            /* enables requested at init */
static volatile uint32_t rearm;   /* a native fallback cleared the faulting thread's enables */
static volatile unsigned ntraps;

static inline uint32_t ee_in(uint32_t x) {
    uint32_t e = x & EXP;
    if (e == 0) return x & SIGN;
    if (e == EXP) return (x & SIGN) | FMAX;
    return x;
}
#define ee_out ee_in   /* inf -> +-Fmax (sign kept), denormal -> signed zero: same mapping */

static inline uint32_t fp_enter(uint32_t rm) {
    uint32_t o = __builtin_sh_get_fpscr();
    __builtin_sh_set_fpscr((o & ~(FPSCR_EN | FPSCR_CAUSE | 3u)) | FPSCR_DN | (rm & 3u));
    return o;
}
static inline void fp_leave(uint32_t o) { __builtin_sh_set_fpscr(o); }
static inline float fsqrt_abs(float x) { x = __builtin_fabsf(x); __asm__("fsqrt %0" : "+f"(x)); return x; }

uint32_t dc_ee_div(uint32_t a, uint32_t b, uint32_t rm) {
    a = ee_in(a); b = ee_in(b);
    if (!(b & EXP)) return ((a ^ b) & SIGN) | FMAX;
    uint32_t o = fp_enter(rm); fu x = {a}, y = {b}, r; r.f = x.f / y.f; fp_leave(o); return ee_out(r.u);
}
uint32_t dc_ee_mul(uint32_t a, uint32_t b, uint32_t rm) {
    uint32_t o = fp_enter(rm); fu x = {ee_in(a)}, y = {ee_in(b)}, r; r.f = x.f * y.f; fp_leave(o); return ee_out(r.u);
}
uint32_t dc_ee_add(uint32_t a, uint32_t b, uint32_t rm) {
    uint32_t o = fp_enter(rm); fu x = {ee_in(a)}, y = {ee_in(b)}, r; r.f = x.f + y.f; fp_leave(o); return ee_out(r.u);
}
uint32_t dc_ee_sqrt(uint32_t a, uint32_t rm) {
    a = ee_in(a);
    if (!(a & EXP)) return 0;   /* +-0 (and flushed denormals) -> +0 */
    uint32_t o = fp_enter(rm); fu x = {a}, r; r.f = fsqrt_abs(x.f); fp_leave(o); return ee_out(r.u);
}
uint32_t dc_ee_cvtw(uint32_t a) {
    a = ee_in(a);
    if (((a >> 23) & 0xFF) >= 158) return (a & SIGN) ? 0x80000000u : 0x7FFFFFFFu;
    uint32_t o = fp_enter(1); fu x = {a}; int32_t r = (int32_t)x.f; fp_leave(o); return (uint32_t)r;
}
static uint32_t ee_rsqrt1(uint32_t a, uint32_t rm) {   /* fsrra: 1/sqrt(x) with EE rsqrt.s rules, numerator +1 */
    a = ee_in(a);
    if (!(a & EXP)) return FMAX;
    uint32_t o = fp_enter(rm); fu x = {a}, r; r.f = 1.0f / fsqrt_abs(x.f); fp_leave(o); return ee_out(r.u);
}

/* ---- symbolisation through gamelink's fnptr.c table (weak: absent in the standalone test) ---- */
struct gfun { uint32_t ps2; void (*fn)(void); };
extern const struct gfun game_funcs[] __attribute__((weak));
extern const unsigned game_funcs_count __attribute__((weak));
static uint32_t (*symtab)[2]; static unsigned nsym;
static int cmp_sym(const void *a, const void *b) {
    uint32_t x = ((const uint32_t *)a)[0], y = ((const uint32_t *)b)[0]; return x < y ? -1 : x > y;
}
static void sym_init(void) {
    if (!game_funcs || !&game_funcs_count || !game_funcs_count) return;
    symtab = malloc(game_funcs_count * sizeof *symtab);
}
/* main.c, after dc_cold_init: game_funcs lies in .cold (the memory above is taken before the pool gets the rest of the heap) */
void dc_fpu_ee_syms(void) {
    if (!symtab) return;
    for (unsigned k = 0; k < game_funcs_count; k++) { symtab[k][0] = (uint32_t)(uintptr_t)game_funcs[k].fn; symtab[k][1] = game_funcs[k].ps2; }
    qsort(symtab, game_funcs_count, sizeof *symtab, cmp_sym); nsym = game_funcs_count;
}
static int sym_of(uint32_t pc, uint32_t *ps2, uint32_t *off) {
    unsigned lo = 0, hi = nsym;
    while (lo < hi) { unsigned m = (lo + hi) / 2; if (symtab[m][0] <= pc) lo = m + 1; else hi = m; }
    if (!lo || pc - symtab[lo - 1][0] >= 0x8000) return 0;
    *ps2 = symtab[lo - 1][1]; *off = pc - symtab[lo - 1][0]; return 1;
}

/* ---- per-site log ---- */
#define NSITE 512
static struct { uint32_t pc, n, a, b, r; const char *op; } site[NSITE];
static unsigned nsites;
static void log_site(uint32_t pc, const char *op, uint32_t a, uint32_t b, uint32_t r, uint32_t pr) {
    unsigned h = (pc >> 1) % NSITE, k;
    for (k = 0; k < NSITE; k++, h = (h + 1) % NSITE) {
        if (site[h].pc == pc) { site[h].n++; return; }
        if (!site[h].pc) break;
    }
    if (k == NSITE) return;
    site[h].pc = pc; site[h].n = 1; site[h].op = op; site[h].a = a; site[h].b = b; site[h].r = r; nsites++;
    char buf[160]; uint32_t ps2, off; int m = snprintf(buf, sizeof buf, "FPUEE %s pc %08lx", op, (unsigned long)pc);
    if (sym_of(pc, &ps2, &off)) m += snprintf(buf + m, sizeof buf - m, " (ps2 %08lx+%lx)", (unsigned long)ps2, (unsigned long)off);
    snprintf(buf + m, sizeof buf - m, " in %08lx %08lx -> ee %08lx pr %08lx\n", (unsigned long)a, (unsigned long)b, (unsigned long)r, (unsigned long)pr);
    dbgio_write_str(buf);
}

/* ---- decode ---- */
static int branch_of(irq_context_t *c, uint32_t pc, uint16_t op, uint32_t *tgt, int *link) {
    uint32_t *R = c->r; unsigned n = (op >> 8) & 15; int32_t d;
    *link = 0;
    if ((op & 0xE000) == 0xA000) {   /* bra / bsr disp12 */
        d = op & 0xFFF; if (d & 0x800) d -= 0x1000; *tgt = pc + 4 + 2 * d; *link = (op & 0xF000) == 0xB000; return 1;
    }
    if ((op & 0xFD00) == 0x8D00) {   /* bt/s, bf/s disp8 */
        d = (int8_t)(op & 0xFF); int t = c->sr & 1, take = (op & 0x0200) ? !t : t;
        *tgt = take ? pc + 4 + 2 * d : pc + 4; return 1;
    }
    if ((op & 0xF0FF) == 0x402B || (op & 0xF0FF) == 0x400B) { *tgt = R[n]; *link = (op & 0xFF) == 0x0B; return 1; }
    if ((op & 0xF0FF) == 0x0023 || (op & 0xF0FF) == 0x0003) { *tgt = pc + 4 + R[n]; *link = (op & 0xFF) == 0x03; return 1; }
    if (op == 0x000B) { *tgt = c->pr; return 1; }
    return 0;
}
/* single-precision FPU instruction at pc -> EE result into the context; 0 = not handled */
static int emulate_at(irq_context_t *c, uint32_t pc, uint32_t pr) {
    uint16_t op = *(const uint16_t *)pc;
    if ((op & 0xF000) != 0xF000 || (c->fpscr & FPSCR_PR)) return 0;
    uint32_t *F = (c->fpscr & FPSCR_FR) ? c->frbank : c->fr, *X = (c->fpscr & FPSCR_FR) ? c->fr : c->frbank;
    unsigned n = (op >> 8) & 15, m = (op >> 4) & 15, rm = c->fpscr & 3;
    uint32_t a = F[n], b = F[m], r;
    const char *nm;
    switch (op & 15) {
    case 0x0: nm = "fadd"; r = dc_ee_add(a, b, rm); F[n] = r; break;
    case 0x1: nm = "fsub"; r = dc_ee_add(a, b ^ SIGN, rm); F[n] = r; break;
    case 0x2: nm = "fmul"; r = dc_ee_mul(a, b, rm); F[n] = r; break;
    case 0x3: nm = "fdiv"; r = dc_ee_div(a, b, rm); F[n] = r; break;
    case 0x4: case 0x5: {   /* fcmp/eq, fcmp/gt on EE-clamped operands */
        fu x = {ee_in(a)}, y = {ee_in(b)}; uint32_t o = fp_enter(rm);
        int t = (op & 15) == 4 ? x.f == y.f : x.f > y.f; fp_leave(o);
        nm = (op & 15) == 4 ? "fcmp/eq" : "fcmp/gt"; r = t; c->sr = (c->sr & ~1u) | t; break;
    }
    case 0xE: nm = "fmac"; b = F[m]; r = dc_ee_add(dc_ee_mul(F[0], b, rm), a, rm); F[n] = r; break;   /* EE MADD: product rounded first */
    case 0xD:
        switch (op & 0xF0) {
        case 0x60: nm = "fsqrt"; b = 0; r = dc_ee_sqrt(a, rm); F[n] = r; break;
        case 0x30: nm = "ftrc"; b = 0; r = dc_ee_cvtw(a); c->fpul = r; break;
        case 0x70: nm = "fsrra"; b = 0; r = ee_rsqrt1(a, rm); F[n] = r; break;
        case 0xE0: {   /* fipr FVm,FVn: FR[n+3] = dot */
            unsigned vn = (op >> 10 & 3) * 4, vm = (op >> 8 & 3) * 4; uint32_t s = 0;
            for (int k = 0; k < 4; k++) s = dc_ee_add(s, dc_ee_mul(F[vm + k], F[vn + k], rm), rm);
            nm = "fipr"; a = F[vn]; b = F[vm]; r = s; F[vn + 3] = s; break;
        }
        case 0xF0:
            if ((op & 0x3FF) == 0x1FD) {   /* ftrv XMTRX,FVn */
                unsigned vn = (op >> 10 & 3) * 4; uint32_t v[4], o2[4];
                memcpy(v, &F[vn], 16);
                for (int i = 0; i < 4; i++) { uint32_t s = 0; for (int j = 0; j < 4; j++) s = dc_ee_add(s, dc_ee_mul(X[4 * j + i], v[j], rm), rm); o2[i] = s; }
                memcpy(&F[vn], o2, 16); nm = "ftrv"; a = v[0]; b = X[0]; r = o2[0]; break;
            }
            return 0;
        default: return 0;
        }
        break;
    default: return 0;
    }
    c->fpscr &= ~FPSCR_CAUSE;
    log_site(pc, nm, a, b, r, pr);
    return 1;
}
int dc_fpu_ee_emulate(irq_context_t *c) {
    uint32_t pc = c->pc, tgt; int link;
    uint16_t op0 = *(const uint16_t *)pc;
    if (branch_of(c, pc, op0, &tgt, &link)) {   /* exception in a delay slot: SPC = the branch */
        if (!emulate_at(c, pc + 2, c->pr)) return 0;
        if (link) c->pr = pc + 4;
        c->pc = tgt; return 1;
    }
    if (!emulate_at(c, pc, c->pr)) return 0;
    c->pc = pc + 2; return 1;
}
static void fpu_exc(irq_t code, irq_context_t *c, void *data) {
    (void)code; (void)data; ntraps++;
    if (dc_fpu_ee_emulate(c)) return;
    uint16_t op = *(const uint16_t *)c->pc;
    log_site(c->pc, "native", op, c->fpscr, 0, c->pr);   /* re-executed with IEEE semantics, traps off until tick */
    c->fpscr &= ~(FPSCR_EN | FPSCR_CAUSE); rearm = 1;
}

void dc_fpu_ee_init(uint32_t enables) {
    sym_init();
    armed = enables & FPSCR_EN;
    irq_set_handler(EXC_FPU, fpu_exc, NULL);
    __builtin_sh_set_fpscr((__builtin_sh_get_fpscr() & ~(FPSCR_EN | FPSCR_CAUSE)) | FPSCR_DN | armed);
    char b[96]; snprintf(b, sizeof b, "FPUEE armed enables %03lx\n", (unsigned long)(armed >> 7));
    dbgio_write_str(b);
}
void dc_fpu_ee_tick(void) {
    if (!rearm) return;
    rearm = 0;
    __builtin_sh_set_fpscr((__builtin_sh_get_fpscr() & ~(FPSCR_EN | FPSCR_CAUSE)) | armed);
}
unsigned dc_fpu_ee_sites(void) { return nsites; }
unsigned dc_fpu_ee_traps(void) { return ntraps; }
void dc_fpu_ee_report(void) {
    char b[160];
    snprintf(b, sizeof b, "FPUEE report: %u traps, %u sites\n", ntraps, nsites); dbgio_write_str(b);
    for (unsigned k = 0; k < NSITE; k++) if (site[k].pc) {
        uint32_t ps2 = 0, off = 0; sym_of(site[k].pc, &ps2, &off);
        snprintf(b, sizeof b, "FPUEE  %-7s pc %08lx ps2 %08lx+%lx x%lu\n", site[k].op, (unsigned long)site[k].pc,
                 (unsigned long)ps2, (unsigned long)off, (unsigned long)site[k].n);
        dbgio_write_str(b);
    }
}
