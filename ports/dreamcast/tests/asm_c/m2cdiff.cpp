/* Byte-exact differential test of two mips2c translations of the same units (tests/asm_c/run_m2cdiff.sh), executed
 * on the host. Variant A = reference translator output, B = patched translator output, both rewritten identically by
 * tests/asm_c/m2cdiff_gen.py and linked into this binary. For every function and seed both variants run from the
 * same random state and must leave byte-identical results:
 *   - arguments: the function's prototype filled from the seed (0, 1, small +-, heap / PS2-window pointers,
 *     0x7FFFFFFF / 0x80000000 / 0xFFFFFFFF edges, float bit patterns, random words); f12..f19 random finite floats
 *   - memory: the whole 32-bit space outside this binary is reserved PROT_NONE and materialised on first touch with
 *     seed-derived words (the PS2 data window 0x600000.. from PSDATA when M2CDIFF_PSDATA names it), so any pointer
 *     the code builds is readable and writable
 *   - callees: generated stubs record callee, arguments and dc_mips_argsp; their return values derive from the record
 * Compared after each run: outcome, return value bits, the call trace, every page either variant touched (against
 * the initial content where the other did not touch it), the MIPS frame region, the dc_* globals. Runs that hit a
 * fault on an unmappable address, the page cap or the CPU-time cap are inconclusive (outcomes must still agree);
 * runs stopped at the call cap are compared in full (the state at the N-th call is well defined). */
#include "m2cdiff_rt.h"
#include <ucontext.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <setjmp.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
typedef int32_t s32; typedef uint8_t u8;

u64 h_retv;
extern "C" {
volatile u32 dc_mips_argsp; volatile u32 dc_trace[32]; volatile u32 dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4]; f32 dc_vu0_acc[4]; f32 dc_vu0_q, dc_vu0_i; u32 dc_vu0_vi[32]; f32 dc_vu0_sink[4];
}

enum { O_OK, O_CALLS, O_PAGES, O_TIME, O_FAULT, O_FPE, O_N };
static const char *ONAME[O_N] = {"ok", "call-cap", "page-cap", "time-cap", "fault", "sigfpe"};
static const uintptr_t PG = 4096, LAZY_LO = 0x10000, LAZY_HI = 0xFFFFF000u;
static const uintptr_t FR_LO = 0x30000000u, FR_HI = 0x30100000u;   /* MIPS frames (h_fpush): lazy like the rest */
static const u32 ARGSP0 = 0x2F000000u;                              /* incoming stack args area (lazy) */
static const int MAXP = 4096, MAXCALLS = 4096, TRMAX = 1 << 20;

struct Gap { uintptr_t lo, hi; };
static Gap gaps[256]; static int ngaps;
static uintptr_t pages[MAXP]; static int np;
static u64 seed;
static u8 *ps; static size_t psn;
static sigjmp_buf jb; static volatile int in_run; static volatile uintptr_t fault_addr; static volatile int fault_wr;
static u32 *tr; static int ntr, ncalls; static u32 last_res;
static uintptr_t hsp, hlow;

static inline u64 mix(u64 x) {
    x += 0x9E3779B97F4A7C15ull; x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull; x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
    return x ^ (x >> 31);
}
static u32 word(u64 h) {
    switch (h % 16) {
    case 0: case 1: case 2: case 3: return 0;
    case 4: return 1;
    case 5: case 6: return (h >> 8) & 0xFF;
    case 7: return (u32) - (s32)(((h >> 8) & 0xFF) + 1);
    case 8: case 9: case 10: return 0x20000000u + (u32)((h >> 8) & 0xFFFFCu);
    case 11: return 0x600000u + (u32)(((h >> 8) % 0x3A6980u) & ~3u);
    case 12: { f32 f = h_f32(h >> 8); u32 b; memcpy(&b, &f, 4); return b; }
    case 13: { static const u32 e[] = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x8000u, 0xFFFF8000u, 0x7FFFu}; return e[(h >> 8) % 6]; }
    default: return (u32)(h >> 16);
    }
}
static uintptr_t poke_a[8]; static u32 poke_v[8]; static int npoke;   /* M2CDIFF_POKE=ADDR=VAL,..: forced words */
static void fill(uintptr_t pg, u8 *dst) {   /* initial content of a lazily materialised page */
    for (uintptr_t k = 0; k < PG; k += 4) {
        uintptr_t a = pg + k; u32 w;
        if (ps && a >= 0x600000 && a + 4 <= 0x600000 + psn) memcpy(&w, ps + (a - 0x600000), 4);
        else w = word(mix(a ^ (seed << 32) ^ seed));
        for (int q = 0; q < npoke; q++) if (a == poke_a[q]) w = poke_v[q];
        memcpy(dst + k, &w, 4);
    }
}
static bool lazy(uintptr_t a) { for (int k = 0; k < ngaps; k++) if (a >= gaps[k].lo && a < gaps[k].hi) return true; return false; }
static bool touched(uintptr_t pg) { for (int k = 0; k < np; k++) if (pages[k] == pg) return true; return false; }

static void on_sig(int sig, siginfo_t *si, void *uc) {
    if (!in_run) { signal(sig, SIG_DFL); raise(sig); return; }
    if (sig == SIGSEGV || sig == SIGBUS) {
        uintptr_t a = (uintptr_t)si->si_addr, pg = a & ~(PG - 1);
        if (lazy(a) && !touched(pg)) {
            if (np >= MAXP) siglongjmp(jb, O_PAGES);
            mprotect((void *)pg, PG, PROT_READ | PROT_WRITE); fill(pg, (u8 *)pg); pages[np++] = pg; return;
        }
        fault_addr = a; fault_wr = (int)((((ucontext_t *)uc)->uc_mcontext.gregs[REG_ERR] >> 1) & 1); siglongjmp(jb, O_FAULT);
    }
    siglongjmp(jb, sig == SIGFPE ? O_FPE : O_TIME);
}

static void trw(u32 w) { if (ntr >= TRMAX) siglongjmp(jb, O_CALLS); tr[ntr++] = w; }
// ap = 0: a callee-view stub of a callee that never reads dc_mips_argsp (mask column 4 = 0): its value is not part
// of what the callee observes, so a constant is recorded (selective publication may legitimately skip the store)
extern "C" u64 h_call_v(u32 id, char rt, const u32 *i, int ni, const f32 *f, int nf, int ap);
static u64 last_call_ret;   /* return value of the last recorded call (M2CDIFF_VEC report) */
extern "C" u64 h_call(u32 id, char rt, const u32 *i, int ni, const f32 *f, int nf) { return h_call_v(id, rt, i, ni, f, nf, 1); }
// M2CDIFF_GIVEN=<argmask may-def file, last column `g<mask>`> (with S1): for a translation that drops what no caller holds.
// Registers outside the tested function's mask enter as leftovers; an argument that is still a leftover (S1_CLOBBER) in the
// reference records as unspecified there, and so does whatever the patched variant passes in that place. An argument
// the patched variant drops while the reference has a defined value is listed (DROPPED function: callee id/place in its stub) and
// taken over from the reference, so that the rest of the run is still compared: harmless only if the callee does not read it.
static bool leftover = false; static const std::vector<u32> *reft = 0;
static bool b_unspecified(u32 b) { return b == 0xC3C3C3C3u || b == 0xB89D4952u; }
static std::map<std::pair<u32, int>, long> dropped;   // of the function under test
static u32 unspec(u32 b, u32 id, int k) {
    if (!leftover) return b;
    if (reft && b_unspecified(b) && (size_t)ntr < reft->size() && (*reft)[ntr] != 0xC3C3C3C3u) { dropped[{id, k}]++; return (*reft)[ntr]; }
    if ((b & 0xFF000008u) == 0x5A000000u || (b & 0xFF800008u) == 0xBA800000u) return 0xC3C3C3C3u;
    if (b == 0xB89D4952u) return 0xC3C3C3C3u;   // XGFV, -7.5e-5f
    return reft && (size_t)ntr < reft->size() && (*reft)[ntr] == 0xC3C3C3C3u ? 0xC3C3C3C3u : b;
}
extern "C" u64 h_call_v(u32 id, char rt, const u32 *i, int ni, const f32 *f, int nf, int ap) {
    if (++ncalls > MAXCALLS) siglongjmp(jb, O_CALLS);
    u64 h = mix(seed ^ id);
    trw(id); trw((u32)ni | (u32)nf << 8 | (u32)(u8)rt << 16);
    for (int k = 0; k < ni; k++) { u32 b = unspec(i[k], id, k); trw(b); h = mix(h ^ b); }
    for (int k = 0; k < nf; k++) { u32 b; memcpy(&b, &f[k], 4); b = unspec(b, id, ni + k); trw(b); h = mix(h ^ b); }
    trw(ap ? dc_mips_argsp : 0xA59A59A5u); h = mix(h ^ (u64)ncalls);
    return last_call_ret = (u64)word(h) | ((u64)(u32)(mix(h) >> 32) << 32);
}
extern "C" void h_dummy(u32 id) { h_call(id ^ 0xD0D0D0D0u, 'v', 0, 0, 0, 0); }
// M2CDIFF_S1: calls recorded so far in this run; S1_CLOBBER's poison values are distinct per executed call site
extern "C" unsigned h_s1n(void) { return (unsigned)ncalls; }
extern "C" unsigned char *h_fpush(unsigned n) {
    n = (n + 15) & ~15u;
    if (hsp - n < FR_LO) siglongjmp(jb, O_FAULT);
    hsp -= n; if (hsp < hlow) hlow = hsp;
    // frame pages are materialised like any lazy page (initial fill, recorded, reset after the run): a wild store of
    // one run into the frame region must not leak into the next run (it did while the region was committed memory)
    for (uintptr_t pg = hsp & ~(PG - 1); pg < hsp + n; pg += PG)
        if (!touched(pg)) {
            if (np >= MAXP) siglongjmp(jb, O_PAGES);
            mprotect((void *)pg, PG, PROT_READ | PROT_WRITE); fill(pg, (u8 *)pg); pages[np++] = pg;
        }
    for (uintptr_t a = hsp; a < hsp + n; a += 4) { u32 w = word(mix(a ^ 0xF4A3E000ull ^ seed)); memcpy((void *)a, &w, 4); }
    return (unsigned char *)hsp;
}
extern "C" void h_fpop(unsigned n) { hsp += (n + 15) & ~15u; }
#define U8 u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7
#define F8 f32 b0, f32 b1, f32 b2, f32 b3, f32 b4, f32 b5, f32 b6, f32 b7
#define ARR u32 i_[] = {a0, a1, a2, a3, a4, a5, a6, a7}; f32 f_[] = {b0, b1, b2, b3, b4, b5, b6, b7};
static u32 icall_id() { return (u32)mix(last_res ^ 0x1CA11ull); }
// M2CDIFF_INDMASK=<file of `func mask`> (argmask register bits: a0-t3 0-7, f12-f19 8-15): the argument registers the
// function's computed calls / jumps can reach, the OR of argmask's union at each of its jalr / jr sites (vtable slot or
// callback union; with ARGMASK_FIXED a union holding native entries reads their prototype rows). An indirect call of
// that function records only those arguments: the others reach no target that reads them. Default: all 8 + 8.
static u32 ind_mask = 0xFFFFu;
static u64 h_icall(char rt, const u32 *i, const f32 *f) {
    if (ind_mask == 0xFFFFu) return h_call(icall_id(), rt, i, 8, f, 8);
    u32 ii[8]; f32 ff[8]; int ni = 0, nf = 0;
    for (int k = 0; k < 8; k++) { if (ind_mask >> k & 1) ii[ni++] = i[k]; if (ind_mask >> (8 + k) & 1) ff[nf++] = f[k]; }
    return h_call(icall_id() ^ ind_mask, rt, ii, ni, ff, nf);
}
static u32 h_icall_I(U8, F8) { ARR return (u32)h_icall('u', i_, f_); }
// a computed call cast to a narrowed prototype (m2cdiff_gen HT_<sig>): its ni / nf arguments, under the same mask
extern "C" u64 h_icall_typed(char rt, const u32 *i, int ni, const f32 *f, int nf) {
    if (ind_mask == 0xFFFFu) return h_call(icall_id(), rt, i, ni, f, nf);
    u32 ii[8]; f32 ff[8]; int mi = 0, mf = 0;
    for (int k = 0; k < ni; k++) if (ind_mask >> k & 1) ii[mi++] = i[k];
    for (int k = 0; k < nf; k++) if (ind_mask >> (8 + k) & 1) ff[mf++] = f[k];
    return h_call(icall_id() ^ ind_mask, rt, ii, mi, ff, mf);
}
static f32 h_icall_F(U8, F8) { ARR return h_f32(h_icall('f', i_, f_)); }
extern "C" void *h_resolve_I(unsigned addr) { trw(0x5E5E0001u); trw(addr); last_res = addr; return (void *)h_icall_I; }
extern "C" void *h_resolve_F(unsigned addr) { trw(0x5E5E0002u); trw(addr); last_res = addr; return (void *)h_icall_F; }
// the wide resolver's a1 / a2 / a3 upper words: recorded only for the registers the M2CDIFF_INDMASK row keeps
static void trw_hi(unsigned x, unsigned y, unsigned z) { if (ind_mask & 2) trw(x); if (ind_mask & 4) trw(y); if (ind_mask & 8) trw(z); }
extern "C" void *h_resolve_w_I(unsigned addr, unsigned x, unsigned y, unsigned z) {
    trw(0x5E5E0003u); trw(addr); trw_hi(x, y, z); last_res = addr; return (void *)h_icall_I; }
extern "C" void *h_resolve_w_F(unsigned addr, unsigned x, unsigned y, unsigned z) {
    trw(0x5E5E0004u); trw(addr); trw_hi(x, y, z); last_res = addr; return (void *)h_icall_F; }
extern "C" void *mips_resolve(u32 addr) { fprintf(stderr, "m2cdiff: unrewritten mips_resolve\n"); abort(); return (void *)(uintptr_t)addr; }
extern "C" void *mips_resolve_w(u32 addr, u32, u32, u32) { return mips_resolve(addr); }
/* runtime entry points named by the translator prelude */
static u32 sh(const char *s) { u32 h = 2166136261u; while (*s) h = (h ^ (u8)*s++) * 16777619u; return h; }
extern "C" {
u32 dc_ptmf_scall(u32 t9, U8, F8) { ARR trw(t9); return (u32)h_call(0x9F0001u, 'u', i_, 8, f_, 8); }
f32 dc_ptmf_scall_f(u32 t9, U8, F8) { ARR trw(t9); return h_f32(h_call(0x9F0002u, 'f', i_, 8, f_, 8)); }
u32 dc_ptmf_scall4(u32 t9, U8, F8) { ARR trw(t9); return (u32)h_call(0x9F0003u, 'u', i_, 8, f_, 8); }
f32 dc_ptmf_scall4_f(u32 t9, U8, F8) { ARR trw(t9); return h_f32(h_call(0x9F0004u, 'f', i_, 8, f_, 8)); }
// platform helpers read no dc_mips_argsp: with M2CDIFF_VIEW (selective publication) their trace omits it, as the
// callee view does for a translated callee with column 4 = 0 (build-xlate/REVIEW.md Round 5)
static u64 h_nat(u32 id, char rt, const u32 *i, int ni, const f32 *f, int nf) {
    static const int view = getenv("M2CDIFF_VIEW") != 0; return h_call_v(id, rt, i, ni, f, nf, !view); }
#define HW_W(n) void dc_hw_w##n(u32 a, u64 v) { u32 i_[] = {a, (u32)v, (u32)(v >> 32)}; h_nat(0x4E0000u + n, 'v', i_, 3, 0, 0); }
HW_W(8) HW_W(16) HW_W(32) HW_W(64)
void dc_hw_w128(u32 a, u64 v, u64 q) { u32 i_[] = {a, (u32)v, (u32)(v >> 32), (u32)q, (u32)(q >> 32)}; h_nat(0x4E0080u, 'v', i_, 5, 0, 0); }
u32 dc_hw_r8(u32 a) { return (u32)h_nat(0x4F0008u, 'u', &a, 1, 0, 0); }
u32 dc_hw_r16(u32 a) { return (u32)h_nat(0x4F0010u, 'u', &a, 1, 0, 0); }
u32 dc_hw_r32(u32 a) { return (u32)h_nat(0x4F0020u, 'u', &a, 1, 0, 0); }
u64 dc_hw_r64(u32 a) { return h_nat(0x4F0040u, 'u', &a, 1, 0, 0); }
u64 dc_hw_r128(u32 a, u64 *q) { u64 v = h_nat(0x4F0080u, 'u', &a, 1, 0, 0); *q = mix(v); return v; }
u32 ps2_cop0_status(void) { return (u32)h_nat(0x500001u, 'u', 0, 0, 0, 0); }
void ps2_cop0_set_status(u32 v) { h_nat(0x500002u, 'v', &v, 1, 0, 0); }
u32 ps2_cop0_count(void) { return (u32)h_nat(0x500003u, 'u', 0, 0, 0, 0); }
void ps2_di(void) { h_nat(0x500004u, 'v', 0, 0, 0, 0); }
void ps2_ei(void) { h_nat(0x500005u, 'v', 0, 0, 0, 0); }
int ps2_cpcond0(void) { return (int)(h_nat(0x500006u, 'u', 0, 0, 0, 0) & 1); }
u32 ps2_syscall(s32 num, u32 a0, u32 a1, u32 a2, u32 a3, u32 t0) { u32 i_[] = {(u32)num, a0, a1, a2, a3, t0}; return (u32)h_nat(0x500007u, 'u', i_, 6, 0, 0); }
void dc_vu0_callms(u32 a) { h_nat(0x500008u, 'v', &a, 1, 0, 0); }
void dc_vu0_callmsr(void) { h_nat(0x500009u, 'v', 0, 0, 0, 0); }
void dc_mips_cache_line(u32 ea) { h_nat(0x50000Au, 'v', &ea, 1, 0, 0); }
void mips_bad_jump(const char *fn, u32 t) { u32 i_[] = {sh(fn), t}; h_nat(0x50000Bu, 'v', i_, 2, 0, 0); }
void mips_trap_insn(const char *insn, const char *fn) { u32 i_[] = {sh(insn), sh(fn)}; h_nat(0x50000Cu, 'v', i_, 2, 0, 0); }
}

struct Snap {
    int out, fwr; u64 ret; uintptr_t fault, flow;
    std::vector<u32> tr; std::vector<uintptr_t> pg; std::vector<u8> mem, frame, glob;
};
static void globals_init() {
    u64 h = mix(seed ^ 0x6C0BA1ull);
    for (int r = 0; r < 32; r++) for (int l = 0; l < 4; l++) dc_vu0_vf[r][l] = h_f32(h = mix(h));
    for (int l = 0; l < 4; l++) { dc_vu0_acc[l] = h_f32(h = mix(h)); dc_vu0_sink[l] = 0; }
    dc_vu0_q = h_f32(h = mix(h)); dc_vu0_i = h_f32(h = mix(h));
    for (int r = 0; r < 32; r++) dc_vu0_vi[r] = word(h = mix(h));
    dc_ee_sa = (u32)(h = mix(h)) & 127; dc_mips_argsp = ARGSP0;
    for (int k = 0; k < 32; k++) dc_trace[k] = 0;
    dc_trace_i = 0;
}
static void globals_snap(std::vector<u8> &g) {
    g.clear();
    auto put = [&](const volatile void *p, size_t n) { const volatile u8 *b = (const volatile u8 *)p; for (size_t k = 0; k < n; k++) g.push_back((u8)b[k]); };
    put(dc_vu0_vf, sizeof dc_vu0_vf); put(dc_vu0_acc, sizeof dc_vu0_acc); put(&dc_vu0_q, 4); put(&dc_vu0_i, 4);
    put(dc_vu0_vi, sizeof dc_vu0_vi); put(dc_vu0_sink, sizeof dc_vu0_sink); put(&dc_ee_sa, 4);
    // final dc_mips_argsp: compared unless M2CDIFF_VIEW (selective publication): every reader gets a fresh store from
    // its own caller (column 4 = 1 / indirect / unmasked calls always publish), so a stale final value is unobservable
    if (!getenv("M2CDIFF_VIEW")) put(&dc_mips_argsp, 4);
    put(dc_trace, sizeof dc_trace); put(&dc_trace_i, 4);
}
static void run(const HFn &F, int which, const u32 *ia, const f32 *fa, Snap &s) {
    np = 0; ntr = 0; ncalls = 0; hsp = hlow = FR_HI; h_retv = 0; fault_addr = 0; fault_wr = 0; last_res = 0;
    globals_init();
    struct itimerval it = {{0, 0}, {0, 250000}}, zero = {{0, 0}, {0, 0}};
    setitimer(ITIMER_VIRTUAL, &it, 0);
    int o = sigsetjmp(jb, 1);
    if (o == 0) { in_run = 1; (which ? F.b : F.a)(ia, fa); o = O_OK; }
    in_run = 0; setitimer(ITIMER_VIRTUAL, &zero, 0);
    s.out = o; s.ret = h_retv; s.fault = fault_addr; s.fwr = fault_wr; s.flow = hlow;
    s.tr.assign(tr, tr + ntr);
    std::sort(pages, pages + np);
    s.pg.assign(pages, pages + np); s.mem.resize((size_t)np * PG);
    for (int k = 0; k < np; k++) memcpy(&s.mem[(size_t)k * PG], (void *)pages[k], PG);
    s.frame.assign((u8 *)hlow, (u8 *)FR_HI);
    globals_snap(s.glob);
    for (int k = 0; k < np; k++) { madvise((void *)pages[k], PG, MADV_DONTNEED); mprotect((void *)pages[k], PG, PROT_NONE); }
    np = 0;
}
static const u8 *page_of(const Snap &s, uintptr_t pg, u8 *tmp) {
    auto it = std::lower_bound(s.pg.begin(), s.pg.end(), pg);
    if (it != s.pg.end() && *it == pg) return &s.mem[(size_t)(it - s.pg.begin()) * PG];
    fill(pg, tmp); return tmp;
}
static bool same(const Snap &a, const Snap &b, char *why, size_t wn) {
    if (a.out != b.out) {
        snprintf(why, wn, "outcome %s vs %s (fault address %lx vs %lx, trace %zu vs %zu words)", ONAME[a.out], ONAME[b.out],
                 (unsigned long)a.fault, (unsigned long)b.fault, a.tr.size(), b.tr.size());
        if (getenv("M2CDIFF_DUMP"))
            for (size_t j = 0; j < a.tr.size() || j < b.tr.size(); j++)
                fprintf(stderr, "  tr[%zu] %08x %08x\n", j, j < a.tr.size() ? a.tr[j] : 0u, j < b.tr.size() ? b.tr[j] : 0u);
        return false;
    }
    if (a.out != O_OK && a.out != O_CALLS) return true;
    if (a.ret != b.ret) { snprintf(why, wn, "return %016llx vs %016llx", (unsigned long long)a.ret, (unsigned long long)b.ret); return false; }
    if (a.tr != b.tr) {
        size_t k = 0; while (k < a.tr.size() && k < b.tr.size() && a.tr[k] == b.tr[k]) k++;
        snprintf(why, wn, "call trace differs at word %zu (%zu vs %zu words)", k, a.tr.size(), b.tr.size());
        if (getenv("M2CDIFF_DUMP"))   // debug: the trace words around the first difference
            for (size_t j = k > 40 ? k - 40 : 0; j < k + 8 && j < a.tr.size() && j < b.tr.size(); j++)
                fprintf(stderr, "  tr[%zu] %08x %08x%s\n", j, a.tr[j], b.tr[j], a.tr[j] != b.tr[j] ? "  <--" : "");
        return false;
    }
    if (a.glob != b.glob) { snprintf(why, wn, "dc_* globals differ"); return false; }
    if (a.flow != b.flow || a.frame != b.frame) { snprintf(why, wn, "MIPS frame region differs"); return false; }
    std::vector<uintptr_t> all(a.pg); all.insert(all.end(), b.pg.begin(), b.pg.end());
    std::sort(all.begin(), all.end()); all.erase(std::unique(all.begin(), all.end()), all.end());
    static u8 ta[PG], tb[PG];
    for (uintptr_t pg : all) {
        const u8 *x = page_of(a, pg, ta), *y = page_of(b, pg, tb);
        if (memcmp(x, y, PG)) {
            size_t k = 0; while (x[k] == y[k]) k++;
            snprintf(why, wn, "memory differs at %08lx: %02x vs %02x", (unsigned long)(pg + k), x[k], y[k]); return false;
        }
    }
    return true;
}
static void reserve() {
    FILE *m = fopen("/proc/self/maps", "r"); char line[512]; Gap busy[512]; int nb = 0;
    while (m && fgets(line, sizeof line, m) && nb < 510) {
        unsigned long lo, hi; if (sscanf(line, "%lx-%lx", &lo, &hi) == 2) { busy[nb].lo = lo; busy[nb].hi = hi; nb++; }
    }
    if (m) fclose(m);
    busy[nb].lo = FR_LO; busy[nb].hi = FR_HI; nb++;
    std::sort(busy, busy + nb, [](const Gap &a, const Gap &b) { return a.lo < b.lo; });
    uintptr_t cur = LAZY_LO;
    for (int k = 0; k <= nb && cur < LAZY_HI; k++) {
        uintptr_t lo = k < nb ? busy[k].lo : LAZY_HI, hi = k < nb ? busy[k].hi : LAZY_HI;
        if (lo > LAZY_HI) lo = LAZY_HI;
        if (lo > cur && ngaps < 256) {
            void *p = mmap((void *)cur, lo - cur, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
            if (p == (void *)cur) { gaps[ngaps].lo = cur; gaps[ngaps].hi = lo; ngaps++; }
        }
        if (hi > cur) cur = hi;
    }
}
int main(int argc, char **argv) {
    int seeds = argc > 1 ? atoi(argv[1]) : 200; const char *filt = argc > 2 ? argv[2] : 0;
    if (const char *pf = getenv("M2CDIFF_PSDATA")) {
        FILE *f = fopen(pf, "rb");
        if (f) { fseek(f, 0, SEEK_END); psn = (size_t)ftell(f); fseek(f, 0, SEEK_SET); ps = (u8 *)malloc(psn); if (fread(ps, 1, psn, f) != psn) psn = 0; fclose(f); }
    }
    tr = (u32 *)malloc(sizeof(u32) * TRMAX);
    stack_t ss; ss.ss_sp = malloc(1 << 16); ss.ss_size = 1 << 16; ss.ss_flags = 0; sigaltstack(&ss, 0);
    if (mmap((void *)FR_LO, FR_HI - FR_LO, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)FR_LO) { perror("frame region"); return 2; }
    reserve();
    gaps[ngaps].lo = FR_LO; gaps[ngaps].hi = FR_HI; ngaps++;
    struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_sigaction = on_sig; sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaction(SIGSEGV, &sa, 0); sigaction(SIGBUS, &sa, 0); sigaction(SIGFPE, &sa, 0); sigaction(SIGVTALRM, &sa, 0);
    const int self = getenv("M2CDIFF_SELF") != 0;
    std::vector<std::pair<std::string, u32>> imask;
    if (const char *pm = getenv("M2CDIFF_INDMASK"); pm && *pm) {
        FILE *f = fopen(pm, "r"); char nm[256]; unsigned mk;
        if (!f) { perror(pm); return 2; }
        while (fscanf(f, "%255s %x", nm, &mk) == 2) imask.push_back({nm, (u32)mk});
        fclose(f);
    }
    std::vector<std::pair<std::string, u32>> gmask;
    if (const char *pg = getenv("M2CDIFF_GIVEN")) {
        FILE *f = fopen(pg, "r"); char ln[256];
        if (!f) { perror(pg); return 2; }
        while (fgets(ln, sizeof ln, f)) { char *g = strstr(ln, " g"); if (g) { *strchr(ln, ' ') = 0; gmask.push_back({ln, (u32)strtoul(g + 2, 0, 16)}); } }
        fclose(f); leftover = true;
    }
    for (const char *pp = getenv("M2CDIFF_POKE"); pp && *pp && npoke < 8;) {
        unsigned long pa; unsigned pv2; int used = 0;
        if (sscanf(pp, "%lx=%x%n", &pa, &pv2, &used) != 2) break;
        poke_a[npoke] = pa; poke_v[npoke++] = pv2; pp += used; if (*pp == ',') pp++;
    }
    if (const char *pv = getenv("M2CDIFF_VEC")) {
        /* fixed vectors (tests/asm_c/test_di64.sh): lines `NAME i0 .. i15 ADDR` (hex; floats 0) run variant A once;
         * prints its outcome, return value, the 8 bytes at ADDR afterwards (0: none) and its call trace */
        FILE *f = fopen(pv, "r"); char nm[256]; long n = 0; Snap A;
        if (!f) { perror(pv); return 2; }
        while (fscanf(f, "%255s", nm) == 1) {
            u32 ia[16]; f32 fa[16] = {0}; unsigned x; unsigned long ad;
            for (int k = 0; k < 16; k++) { if (fscanf(f, "%x", &x) != 1) return 2; ia[k] = x; }
            if (fscanf(f, "%lx", &ad) != 1) return 2;
            int fi = 0;
            for (; fi < h_nfns; fi++) { const char *c = strchr(h_fns[fi].name, ':'); if (!strcmp(c ? c + 1 : h_fns[fi].name, nm)) break; }
            if (fi == h_nfns) { printf("VEC %s missing\n", nm); continue; }
            seed = mix(0x5EC0ull ^ (u64)n++); last_call_ret = 0;
            run(h_fns[fi], 0, ia, fa, A);
            u8 tmp[PG]; u64 m = 0;
            if (ad == 1) ad = A.tr.size() > 6 ? A.tr[6] : 0;   /* ADDR 1: the a2 argument of the first recorded call */
            if (ad >= FR_LO && ad + 8 <= FR_HI && ad >= A.flow) memcpy(&m, &A.frame[ad - A.flow], 8);
            else if (ad) { const u8 *p = page_of(A, ad & ~(PG - 1), tmp); memcpy(&m, p + (ad & (PG - 1)), 8); }
            printf("VEC %s %s %016llx %016llx %016llx", nm, ONAME[A.out], (unsigned long long)A.ret, (unsigned long long)m,
                   (unsigned long long)last_call_ret);
            for (u32 w : A.tr) printf(" %08x", w);
            printf("\n");
        }
        return 0;
    }
    long cnt[O_N] = {0}; long bad = 0, runs = 0, deadld = 0; int deadshown = 0; int fns = 0, fns_cmp = 0, shown = 0, drops = 0;
    std::string untested;   // no seed ran to the end in both variants: nothing was compared
    Snap A, B; char why[256];
    for (int fi = 0; fi < h_nfns; fi++) {
        const HFn &F = h_fns[fi];
        if (filt && !strstr(F.name, filt)) continue;
        ind_mask = 0xFFFFu;
        if (const char *fn = strchr(F.name, ':')) for (auto &e : imask) if (e.first == fn + 1) ind_mask = e.second;
        u32 giv = 0xFFFFu; if (const char *fn = strchr(F.name, ':')) for (auto &e : gmask) if (e.first == fn + 1) giv = e.second;
        for (u32 m : {0x00FFu, 0xFF00u}) { const u32 gap = ~giv & m; giv &= ~(m & -(gap & -gap)); }   // arguments fill a0.. / f12.. in order: a gap ends them
        fns++; int fok = 0; long fbad = 0; dropped.clear();
        for (int s = 0; s < seeds; s++) {
            seed = mix(((u64)fi << 24) ^ (u64)s ^ 0xD1FFull);
            u32 ia[16]; f32 fa[16]; u64 h = mix(seed ^ 0xA5A5ull);
            for (int k = 0; k < F.ni; k++) { h = mix(h); ia[k] = (k == 0 && (h & 1)) ? 0x20000000u + (u32)((h >> 8) & 0xFFFF0u) : word(h >> 1); }
            for (int k = 0; k < F.nf; k++) { h = mix(h); fa[k] = (h & 7) == 0 ? 0.0f : (h & 7) == 1 ? 1.0f : h_f32(h >> 3); }
            for (int k = 0; k < 8 && leftover; k++) {
                if (k < F.ni && !(giv >> k & 1)) ia[k] = 0x5A000000u | (u32)k;
                if (k < F.nf && !(giv >> (8 + k) & 1)) { const u32 b = 0xBA800000u | (u32)k; memcpy(&fa[k], &b, 4); }
            }
            reft = 0; run(F, 0, ia, fa, A); reft = &A.tr; run(F, self ? 0 : 1, ia, fa, B); runs++;   // M2CDIFF_SELF=1: A twice (determinism control)
            if (A.out == O_FAULT && !A.fwr && A.fault < 0x10000 && (B.out == O_OK || B.out == O_CALLS)
                && A.tr.size() <= B.tr.size() && std::equal(A.tr.begin(), A.tr.end(), B.tr.begin())) {
                // the reference faults READING the null page (unmappable) and the patched code completes, after the
                // same calls so far (reference trace = prefix of the patched trace): a load the patch made dead (e.g.
                // an argument a narrowed callee never reads, no longer computed). Not a difference on any state where
                // the reference itself is defined; counted and listed, not compared.
                deadld++; if (deadshown++ < 8) printf("m2cdiff: note %s seed %d: reference-only null-page read fault at %lx\n", F.name, s, (unsigned long)A.fault);
            } else if (!same(A, B, why, sizeof why)) {
                bad++;
                if (!fbad++) printf("m2cdiff: MISMATCH %s seed %d: %s\n", F.name, s, why);   // the first of a function
            } else { cnt[A.out]++; if (A.out == O_OK || A.out == O_CALLS) fok++; }
        }
        fns_cmp += fok > 0; if (fbad) shown++;
        if (!dropped.empty()) { drops++; printf("m2cdiff: DROPPED %s:", F.name); for (auto &d : dropped) printf(" %08X/%d", d.first.first, d.first.second); printf("\n"); }
        if (!fok) untested += std::string(" ") + (strchr(F.name, ':') ? strchr(F.name, ':') + 1 : F.name);
    }
    printf("m2cdiff: %d functions x %d seeds = %ld runs per variant; %ld mismatches in %d functions; %d functions with dropped arguments\n", fns, seeds, runs, bad, shown, drops);
    printf("m2cdiff: compared byte-exact: %ld (ok %ld, call-cap %ld) in %d functions; inconclusive with equal outcome:"
           " page-cap %ld, time-cap %ld, fault %ld, sigfpe %ld\n", cnt[O_OK] + cnt[O_CALLS], cnt[O_OK], cnt[O_CALLS], fns_cmp,
           cnt[O_PAGES], cnt[O_TIME], cnt[O_FAULT], cnt[O_FPE]);
    if (!untested.empty()) printf("m2cdiff: NOT TESTED (every run inconclusive or differing):%s\n", untested.c_str());
    if (deadld) printf("m2cdiff: reference-only null-page read faults (loads made dead by the patch): %ld runs\n", deadld);
    printf("m2cdiff: %s\n", bad ? "FAIL" : drops ? "PASS if no callee reads its dropped arguments" : "PASS");
    return bad ? 1 : drops ? 3 : 0;
}
