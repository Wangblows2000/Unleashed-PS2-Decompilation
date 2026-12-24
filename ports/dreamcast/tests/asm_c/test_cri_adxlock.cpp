// Differential test: native CRI ADXPS2 lock / unlock (src/platform/cri_adxlock_dc.c) against the translated MIPS
// (gamelink's mips2c output of func_006A4CF0 / 4D78 / 54E8 / 5550 and the EE syscall stubs 0x658150 / 6580F0 /
// 658160 / 6581D0 / 6581F0). Both run on a stack in the low 2 GiB (the translation keeps addresses in u32) against the
// PS2 globals mapped at their original addresses, with one EE thread model behind ps2_syscall (translated stubs) and
// dc_ps2k_thread_call (native). Every syscall (number, arguments, result) goes to a trace; inside each syscall the
// model may change the globals and thread states the code reads afterwards (other EE threads run there), driven by a
// PRNG keyed on the call index, so both variants see the same changes only if they make the same calls in the same
// order. Compared after every top-level call: return value, trace, the 11 globals. Build/run: test_cri_adxlock.sh.
// The scheduler's combined lock / unlock sequences (dc_ps2k_ee_cri_lock / _unlock) run here as the same model calls:
// pass 0 (other threads run inside every syscall) they decline (0: the native code makes every call itself); pass 1
// (nothing runs between the calls, as inside the scheduler's interrupt-masked step) they make none, the first part or
// all of the sequence, chosen per call by a PRNG, and the native code the rest.
// Also the CRI SJ lock / unlock wrappers (func_006C4808 / 4868 vs dc_cri_sj_lock / unlock): their callbacks are tokens
// that the test's mips_resolve_w maps to adapters (recording arguments, then calling that variant's lock / unlock); the
// owner-mismatch report func_006C4A28 is a recording stub. On the DC the native wrappers call the native lock / unlock
// directly when the slot holds its address (the same function mips_resolve_w returns there); here the slots hold
// tokens or the native lock / unlock addresses (truncated to 32 bits, as the native code compares them), so both the
// computed-call path and the direct one are compared (the translation resolves a native address to a silent adapter
// calling the translated lock / unlock).
// Also the CRI server handle step (func_006B47A0 vs dc_cri_adx_step, op 6) on a handle at its original address, with
// the translated func_006B47D0 and recording stubs for what it calls (0x6B4070 / 4258 / 46A0): the native step's
// whole-pair path (dc_ps2k_ee_cri_idle, here the model's lock then unlock syscall sequences; pass 1 only, chosen per call
// by the PRNG) against the translated lock / test / unlock. Op 7: the whole server tick (func_006B4888 vs
// dc_cri_adx_server) over four handles, whose stubs change handle states.
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>

typedef uint32_t u32;
extern "C" {
u32 func_006A4CF0(u32, u32, u32, u32, volatile u32);
u32 func_006A4D78(u32, u32, u32, u32, volatile u32);
u32 func_006A54E8(u32, u32, u32, u32, volatile u32);
u32 func_006A5550(u32, u32, u32, u32, volatile u32);
int32_t dc_cri_adxps2_lock(void);
int32_t dc_cri_adxps2_unlock(void);
int32_t dc_cri_adxps2_resume_srv(int32_t);
int32_t dc_cri_adxps2_suspend_srv(int32_t);
u32 func_006C4808(u32, u32, u32, u32, volatile u32, volatile u32, volatile u32, volatile u32, float, float, float, float, float, float, float, float);
u32 func_006C4868(u32, u32, u32, u32, volatile u32, volatile u32, volatile u32, volatile u32, float, float, float, float, float, float, float, float);
u32 dc_cri_sj_lock(u32, u32, u32, u32, u32, u32, u32, u32, float, float, float, float, float, float, float, float);
// the owner thunks (lock / unlock with a0 = 1, 2, 4): translated 0x6C48F8 / 4928 / 4958, 0x6C4910 / 49A0 / 49D0
#define SJT(n) u32 n(u32, u32, u32, u32, u32, u32, u32, u32, float, float, float, float, float, float, float, float);
SJT(func_006C48F8) SJT(func_006C4928) SJT(func_006C4958) SJT(func_006C4910) SJT(func_006C49A0) SJT(func_006C49D0)
SJT(dc_cri_sj_lock_o1) SJT(dc_cri_sj_lock_o2) SJT(dc_cri_sj_lock_o4) SJT(dc_cri_sj_unlock_o1) SJT(dc_cri_sj_unlock_o2) SJT(dc_cri_sj_unlock_o4)
u32 dc_cri_sj_unlock(u32, u32, u32, u32, u32, u32, u32, u32, float, float, float, float, float, float, float, float);
SJT(func_006B47A0) SJT(dc_cri_adx_step) SJT(func_006B4888) SJT(dc_cri_adx_server)
volatile u32 dc_mips_argsp;
}

// NEST LPRIO SRVTID SVPRIO SVTID | SJ lock fn, arg, unlock fn, arg, SJ nest, owner
enum { NG = 11 };
static const u32 G[NG] = { 0x784D20, 0x784CF0, 0x784D78, 0x78C610, 0x78C614, 0x8BC8C0, 0x8BC8C4, 0x8BC8C8, 0x8BC8CC, 0x7A2320, 0x7A2324 };
enum : u32 { TOK_LOCK = 0x00A40000u, TOK_UNLOCK = 0x00A40100u, TOK_OTHER = 0x00A40200u, TOK_SRV = 0x00A40300u };
#define NAT_L ((u32)(uintptr_t)&dc_cri_adxps2_lock)     /* the native callbacks, as cri_adxlock_dc.c compares them */
#define NAT_U ((u32)(uintptr_t)&dc_cri_adxps2_unlock)
static int32_t gval(int i, uint64_t v) {   // a plausible value for global i
    static const u32 fns[] = { 0, TOK_LOCK, TOK_UNLOCK, TOK_OTHER, TOK_LOCK, TOK_UNLOCK };
    if ((i == 5 || i == 7) && v % 9 >= 5) return (int32_t)(v % 9 == 8 ? (i == 5 ? NAT_U : NAT_L) : i == 5 ? NAT_L : NAT_U);
    if (i == 5) return (int32_t)fns[v % 6 == 2 ? 1 : v % 6];
    if (i == 7) return (int32_t)fns[v % 6 == 1 ? 2 : v % 6];
    if (i == 6 || i == 8) return (int32_t)(v % 3 == 0 ? 0x7A0000u + (u32)(v >> 8 & 0xFF0) : (u32)(v >> 8));
    if (i == 10) return (int32_t)(v % 5);
    return (int32_t)(v % 5) - 1;   // -1..3
}
static volatile int32_t &g(int i) { return *(volatile int32_t *)(uintptr_t)G[i]; }

// ---- EE thread model ----
enum { NT = 8 };
static int cur, prio[NT], status[NT];   // status: 0 unused, 1 RUN, 2 READY, 4 WAIT, 8 SUSPEND, 0xC WAITSUSPEND, 0x10 DORMANT
static uint64_t rng;
static uint64_t nxt(uint64_t &s) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
static unsigned ncall, seed_scn;
static char trace[1 << 16]; static unsigned tlen;
static void tr(const char *f, ...) __attribute__((format(printf, 1, 2)));
static void tr(const char *f, ...) {
    va_list ap; va_start(ap, f);
    int n = vsnprintf(trace + tlen, sizeof trace - tlen, f, ap); va_end(ap);
    if (n > 0) tlen += (unsigned)n < sizeof trace - tlen ? (unsigned)n : 0;
}
static int valid(int id) { return id >= 1 && id < NT && status[id] && status[id] != 0x10; }
static int pass;   // 1: no perturbation, combined sequences taken
static uint64_t crng = 1;
static void perturb(void) {   // other EE threads ran inside this syscall
    if (pass) return;
    uint64_t s = (uint64_t)seed_scn * 0x9E3779B97F4A7C15ull + ncall * 0xD1B54A32D192ED03ull + 1;
    for (int k = 0; k < 3; k++) nxt(s);
    unsigned r = (unsigned)nxt(s);
    if (r % 7 == 0) { int i = (int)(r / 7 % NG); g(i) = gval(i, nxt(s)); }   // a global changes
    if (r % 11 == 0) { int t = 1 + (int)(nxt(s) % (NT - 1)); static const int st[] = { 1, 2, 4, 8, 0xC, 0x10, 0 }; if (t != cur) status[t] = st[nxt(s) % 7]; }
}
static u32 *host_ptr(u32 p) { return (u32 *)(uintptr_t)p; }   // stacks and globals are below 2 GiB
static u32 sysc(int n, u32 a0, u32 a1) {
    int32_t r;
    switch (n) {
    case 0x2F: r = cur; break;
    case 0x29: { int id = a0 ? (int)a0 : cur; if (!valid(id) || (int32_t)a1 < 0 || (int32_t)a1 > 127) { r = -1; break; } r = prio[id]; prio[id] = (int)a1; break; }
    // a failed ReferThreadStatus leaves the buffer alone and the MIPS reads its stale status word; the native code takes
    // status 0 there (cri_adxlock_dc.c, the one documented difference: invalid server tid, never seen). Per op the stack
    // starts zeroed, but the server step (op 6) makes a lock and an unlock in one op, so the word reads 0 here too.
    case 0x30: { int id = a0 ? (int)a0 : cur; if (!valid(id)) { if (a1) host_ptr(a1)[0] = 0; r = -1; break; }
        if (a1) { u32 *st = host_ptr(a1); for (int i = 0; i < 12; i++) st[i] = 0xA5A50000u + (u32)i; st[0] = (u32)status[id]; st[7] = (u32)prio[id]; }
        r = status[id]; break; }   // no buffer (a1 = 0): status only, as dc_ps2k_thread.c refer_status
    case 0x37: { int id = (int)a0; if (!valid(id) || id == cur) { r = -1; break; }
        if (status[id] == 2) status[id] = 8; else if (status[id] == 4) status[id] = 0xC; else { r = -1; break; } r = id; break; }
    case 0x39: { int id = (int)a0; if (!valid(id)) { r = -1; break; }
        if (status[id] == 8) status[id] = 2; else if (status[id] == 0xC) status[id] = 4; else { r = -1; break; } r = id; break; }
    default: fprintf(stderr, "unexpected syscall 0x%x\n", n); exit(2);
    }
    // only the arguments the service reads: 0x2F none, 0x29 id + priority, 0x30 id (+ buffer), 0x37 / 0x39 id
    tr(" %x(%d,%d)=%d", n, n == 0x2F ? 0 : (int)a0, n == 0x29 ? (int)a1 : 0, (int)r);
    ncall++;
    perturb();
    return (u32)r;
}
extern "C" u32 ps2_syscall(int32_t num, u32 a0, u32 a1, u32, u32, u32) { return sysc(num, a0, a1); }
extern "C" u32 dc_ps2k_thread_call(int n, u32 a0, u32 a1) { return sysc(n, a0, a1); }
// the scheduler's fast entry points the native code calls (each equal to dc_ps2k_thread_call: test_ps2k_fastcalls.sh)
extern "C" u32 dc_ps2k_ee_get_tid(void) { return sysc(0x2F, 0, 0); }
extern "C" u32 dc_ps2k_ee_change_prio(u32 id, u32 p) { return sysc(0x29, id, p); }
extern "C" u32 dc_ps2k_ee_refer(u32 id, u32 st) { return sysc(0x30, id, st); }
extern "C" u32 dc_ps2k_ee_suspend(u32 id) { return sysc(0x37, id, 0); }
extern "C" u32 dc_ps2k_ee_resume(u32 id) { return sysc(0x39, id, 0); }
static int32_t srvst(u32 srv) { int32_t s = (int32_t)sysc(0x30, srv, 0); return s == -1 ? 0 : s; }
extern "C" int dc_ps2k_ee_cri_lock(u32 lprio, u32 srv, volatile int32_t *svp, volatile int32_t *svt) {
    int k = pass ? (int)(nxt(crng) % 3) : 0;
    if (!k) return 0;
    u32 id = sysc(0x2F, 0, 0), op = sysc(0x29, id, lprio);
    *svp = (int32_t)op; *svt = (int32_t)id;
    if (k == 1) return 1;
    if (srv) { int32_t s = srvst(srv); if (s == 8 || s == 0xC) sysc(0x39, srv, 0); }
    return 2;
}
extern "C" int dc_ps2k_ee_cri_unlock(u32 srv, u32 svprio) {
    int k = pass ? (int)(nxt(crng) % 3) : 0;
    if (!k) return 0;
    if (srv) { int32_t s = srvst(srv); if (s != 8 && s != 0xC) sysc(0x37, srv, 0); }
    if (k == 1) return 1;
    sysc(0x29, sysc(0x2F, 0, 0), svprio);
    return 2;
}

// the whole pair (dc_ps2k_thread.c): the lock's and then the unlock's sequence, the unlock with the priority the lock
// stored; or nothing (0). Only where nothing else runs (pass 1).
static unsigned long npair;   // whole pairs made
extern "C" int dc_ps2k_ee_cri_idle(u32 lprio, u32 srv, u32 n, volatile int32_t *svp, volatile int32_t *svt) {
    if (!pass || nxt(crng) % 2) return 0;
    for (npair += n; n; n--) {
        u32 id = sysc(0x2F, 0, 0), op = sysc(0x29, id, lprio);
        *svp = (int32_t)op; *svt = (int32_t)id;
        if (srv) { int32_t s = srvst(srv); if (s == 8 || s == 0xC) sysc(0x39, srv, 0); }
        if (srv) { int32_t s = srvst(srv); if (s != 8 && s != 0xC) sysc(0x37, srv, 0); }
        sysc(0x29, sysc(0x2F, 0, 0), (u32)*svp);
    }
    return 1;
}
extern "C" { volatile int dc_ps2k_pending; }
extern "C" void dc_ps2k_thread_poll(void) { tr(" poll"); }

// ---- the server step's callees: 0x6B47D0 translated; what it calls, recording stubs ----
static unsigned stubn;   // stub calls so far (state: both variants see the same results)
enum : u32 { HBASE = 0x78F0A8u, HSIZE = 0x32Cu, HPRE = 0x14u };   // HPRE: the tick's callback words before them
static void hpoke(void) {   // the handle work may change any handle's state (both variants: the same change)
    u32 v = stubn * 0x9E3779B1u; volatile uint8_t *h = (volatile uint8_t *)(uintptr_t)(HBASE + HSIZE * (v >> 8 & 3));
    if (v >> 28 < 6) h[v >> 27 & 1 ? 1 : 3] = (uint8_t)(v >> 12 & 3);
}
#define STUB(name, tag) extern "C" u32 name(u32 a0, u32 a1) { \
    u32 r = (stubn * 2654435761u >> 7) % 3 == 0 ? 0xFFFFFFFFu : 0x40u + stubn; stubn++; hpoke(); \
    tr(" " tag "(%x,%x)=%x", a0, a1, r); return r; }
STUB(func_006B4070, "S4070") STUB(func_006B4258, "S4258") STUB(func_006B46A0, "S46A0")

// ---- SJ wrapper callbacks ----
static int op_native;
static u32 fbits(float f) { u32 u; memcpy(&u, &f, 4); return u; }
#define ADP(name, body) static u32 name(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, float f12, float f13, \
    float f14, float f15, float f16, float f17, float f18, float f19) { \
    tr(" " #name "(%x,%x,%x,%x,%x,%x,%x,%x|%x,%x)", a0, a1, a2, a3, t0, t1, t2, t3, fbits(f12), fbits(f19)); \
    (void)f13; (void)f14; (void)f15; (void)f16; (void)f17; (void)f18; body }
u32 j5 = 0xDEAD0000u;
ADP(cbL, { u32 r = op_native ? (u32)dc_cri_adxps2_lock() : func_006A4CF0(j5, j5, j5, j5, j5); tr("=%d", (int)r); return r; })
ADP(cbU, { u32 r = op_native ? (u32)dc_cri_adxps2_unlock() : func_006A4D78(j5, j5, j5, j5, j5); tr("=%d", (int)r); return r; })
ADP(cbO, { return 0x5555u + a0; })
// the server tick's second callback: the translation passes it a0 only
static u32 cbS(u32 a0, u32, u32, u32, u32, u32, u32, u32, float, float, float, float, float, float, float, float) { tr(" cbS(%x)", a0); return 0x6666u + a0; }
// a slot holding a native callback: the translation resolves it (no trace: the native code calls it directly)
static u32 qL(u32, u32, u32, u32, u32, u32, u32, u32, float, float, float, float, float, float, float, float) { return func_006A4CF0(j5, j5, j5, j5, j5); }
static u32 qU(u32, u32, u32, u32, u32, u32, u32, u32, float, float, float, float, float, float, float, float) { return func_006A4D78(j5, j5, j5, j5, j5); }
extern "C" void *mips_resolve_w(u32 addr, u32 h1, u32 h2, u32 h3) {
    if (addr == NAT_L) return (void *)qL;
    if (addr == NAT_U) return (void *)qU;
    tr(" R(%x,%x,%x,%x)", addr, h1, h2, h3);
    if (addr == TOK_LOCK) return (void *)cbL;
    if (addr == TOK_UNLOCK) return (void *)cbU;
    if (addr == TOK_OTHER) return (void *)cbO;
    if (addr == TOK_SRV) return (void *)cbS;
    fprintf(stderr, "resolve of %x\n", addr); exit(2);
}
extern "C" u32 func_006C4A28(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, float f12, float f13, float f14,
                             float f15, float f16, float f17, float f18, float f19) {
    (void)f13; (void)f14; (void)f15; (void)f16; (void)f17; (void)f18;
    tr(" E(%x,%x,%x,%x,%x,%x,%x,%x|%x,%x)", a0, a1, a2, a3, t0, t1, t2, t3, fbits(f12), fbits(f19));
    return 0x77u;
}

// ---- run one top-level op on the low stack ----
static ucontext_t main_ctx, op_ctx;
static int op_kind, op_thunk; static int32_t op_arg, op_ret; static u32 op_w[8]; static float op_f[8];
typedef u32 (*sjfn)(u32, u32, u32, u32, u32, u32, u32, u32, float, float, float, float, float, float, float, float);
static void op_entry(void) {
    if (op_kind == 6) {   // server step on handle op_w[0]
        const u32 *w = op_w; const float *f = op_f;
        op_ret = (int32_t)(op_native ? dc_cri_adx_step : func_006B47A0)(w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
    } else if (op_kind == 7) {   // server tick over the four handles
        const u32 *w = op_w; const float *f = op_f;
        op_ret = (int32_t)(op_native ? dc_cri_adx_server : func_006B4888)(w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
    } else if (op_kind >= 4 && op_thunk) {   // owner thunk 1 / 2 / 3 (= owner 1, 2, 4)
        static const sjfn mips[2][3] = { { func_006C48F8, func_006C4928, func_006C4958 }, { func_006C4910, func_006C49A0, func_006C49D0 } };
        static const sjfn nat[2][3] = { { dc_cri_sj_lock_o1, dc_cri_sj_lock_o2, dc_cri_sj_lock_o4 }, { dc_cri_sj_unlock_o1, dc_cri_sj_unlock_o2, dc_cri_sj_unlock_o4 } };
        const u32 *w = op_w; const float *f = op_f;
        op_ret = (int32_t)(op_native ? nat : mips)[op_kind - 4][op_thunk - 1](w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
    } else if (op_kind >= 4) {
        const u32 *w = op_w; const float *f = op_f;
        if (op_native) op_ret = (int32_t)(op_kind == 4 ? dc_cri_sj_lock : dc_cri_sj_unlock)(w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
        else op_ret = (int32_t)(op_kind == 4 ? func_006C4808 : func_006C4868)(w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
    } else if (op_native) {
        switch (op_kind) { case 0: op_ret = dc_cri_adxps2_lock(); break; case 1: op_ret = dc_cri_adxps2_unlock(); break;
        case 2: op_ret = dc_cri_adxps2_resume_srv(op_arg); break; default: op_ret = dc_cri_adxps2_suspend_srv(op_arg); }
    } else {
        u32 j = j5;   // the translated callees' unused argument registers
        switch (op_kind) { case 0: op_ret = (int32_t)func_006A4CF0(j, j, j, j, j); break; case 1: op_ret = (int32_t)func_006A4D78(j, j, j, j, j); break;
        case 2: op_ret = (int32_t)func_006A54E8((u32)op_arg, j, j, j, j); break; default: op_ret = (int32_t)func_006A5550((u32)op_arg, j, j, j, j); }
    }
}
static char *low_stack;
static void run_op(int kind, int native, int32_t arg) {
    op_kind = kind; op_native = native; op_arg = arg;
    // fresh (zero) stack words: the MIPS reads its status buffer even after a failed ReferThreadStatus (invalid tid),
    // i.e. stale stack contents; the native buffer starts zeroed (cri_adxlock_dc.c). Same stale value for both here.
    memset(low_stack + (1 << 20) - (16 << 10), 0, 16 << 10);
    getcontext(&op_ctx);
    op_ctx.uc_stack.ss_sp = low_stack; op_ctx.uc_stack.ss_size = 1 << 20; op_ctx.uc_link = &main_ctx;
    makecontext(&op_ctx, op_entry, 0);
    swapcontext(&main_ctx, &op_ctx);
}

struct State { int cur, prio[NT], status[NT]; int32_t gl[NG]; unsigned ncall, stubn; uint8_t hd[HPRE + 4 * HSIZE]; };
static void save(State &s) { s.cur = cur; memcpy(s.prio, prio, sizeof prio); memcpy(s.status, status, sizeof status); for (int i = 0; i < NG; i++) s.gl[i] = g(i); s.ncall = ncall; s.stubn = stubn; memcpy(s.hd, (void *)(uintptr_t)(HBASE - HPRE), sizeof s.hd); }
static void load(const State &s) { cur = s.cur; memcpy(prio, s.prio, sizeof prio); memcpy(status, s.status, sizeof status); for (int i = 0; i < NG; i++) g(i) = s.gl[i]; ncall = s.ncall; stubn = s.stubn; memcpy((void *)(uintptr_t)(HBASE - HPRE), s.hd, sizeof s.hd); }

int main(int argc, char **argv) {
    unsigned scenarios = argc > 1 ? (unsigned)atoi(argv[1]) : 20000, steps = argc > 2 ? (unsigned)atoi(argv[2]) : 40;
    static const u32 pages[] = { 0x784000u, 0x78C000u, 0x7A2000u, 0x8BC000u, 0x78F000u };
    for (u32 base : pages)
        if (mmap((void *)(uintptr_t)base, 0x1000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)base) { perror("map globals"); return 2; }
    low_stack = (char *)mmap(NULL, 1 << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (low_stack == MAP_FAILED) { perror("low stack"); return 2; }
    static char tA[1 << 16], tB[1 << 16];
    unsigned long checks = 0, calls = 0;   // calls: syscalls made by the MIPS variant
    for (unsigned scn = 0; scn < 2 * scenarios; scn++) {
        pass = scn >= scenarios; crng = 0x9E3779B97F4A7C15ull ^ scn;
        seed_scn = scn; rng = 0x1234567ull + scn * 7919ull; nxt(rng);
        State s0; memset(&s0, 0, sizeof s0);
        for (int t = 1; t < NT; t++) { static const int st[] = { 1, 2, 4, 8, 0xC, 0x10, 0, 2, 4 }; s0.status[t] = st[nxt(rng) % 9]; s0.prio[t] = (int)(nxt(rng) % 128); }
        s0.cur = 1 + (int)(nxt(rng) % (NT - 1)); s0.status[s0.cur] = 1;
        s0.gl[0] = (int32_t)(nxt(rng) % 4) - (nxt(rng) % 8 == 0);              // nest: -1..3, mostly 0..3
        s0.gl[1] = (int32_t)(nxt(rng) % 128); s0.gl[2] = (int32_t)(nxt(rng) % NT) - (nxt(rng) % 16 == 0);   // server tid: -1..7
        s0.gl[3] = (int32_t)(nxt(rng) % 130) - 1; s0.gl[4] = (int32_t)(nxt(rng) % NT);
        for (int i = 5; i < NG; i++) s0.gl[i] = gval(i, nxt(rng));
        State a = s0, b = s0;
        for (unsigned k = 0; k < steps; k++) {
            int kind = (int)(nxt(rng) % 20); kind = kind < 4 ? 0 : kind < 8 ? 1 : kind == 8 ? 2 : kind == 9 ? 3 : kind < 13 ? 4 : kind < 16 ? 5 : kind < 19 ? 6 : 7;
            int32_t arg = (int32_t)(nxt(rng) % (NT + 1)) - 1;
            op_thunk = kind >= 4 ? (int)(nxt(rng) % 4) : 0;   // SJ ops: direct, or through an owner thunk
            for (int i = 0; i < 8; i++) { uint64_t v = nxt(rng); op_w[i] = v % 4 == 0 ? (u32)(v >> 40) % 4 : (u32)(v >> 16); op_f[i] = (float)(int32_t)(v >> 32) / 64.0f; }
            if (kind == 6) {   // a handle and the fields 0x6B47D0 reads (byte 0 = 1: in use), the same in both states
                uint64_t v = nxt(rng); u32 o = HSIZE * (u32)(v % 4);
                static const uint8_t b0[] = { 1, 1, 0, 2, 0xFF, 0 }, b1[] = { 1, 2, 2, 0, 3, 1 };
                u32 w320 = (v >> 32) % 3 == 0 ? 0 : (v >> 32) % 3 == 1 ? 1 : 2;
                State *sts[2] = { &a, &b };
                for (State *st : sts) {
                    st->hd[HPRE + o] = b0[(v >> 8) % 6]; st->hd[HPRE + o + 1] = b1[(v >> 16) % 6]; st->hd[HPRE + o + 3] = (uint8_t)((v >> 24) % 3 == 0);
                    memcpy(st->hd + HPRE + o + 0x320, &w320, 4);
                }
                op_w[0] = HBASE + o;
            }
            if (kind == 7) {   // four handles (all quiet half the time) and the two callbacks
                uint64_t v = nxt(rng); const bool q = v & 1; State *sts[2] = { &a, &b };
                u32 cb[4] = { (v >> 1) % 4 ? 0 : (u32)TOK_OTHER, 0x1111, (v >> 4) % 4 ? 0 : (u32)TOK_SRV, 0x2222 };
                for (u32 k2 = 0; k2 < 4; k2++) {
                    v = nxt(rng); const u32 o = HPRE + HSIZE * k2, w320 = (v >> 32) % 4;
                    for (State *st : sts) {
                        st->hd[o] = (v >> 8) % 3 != 0; st->hd[o + 1] = q ? 2 + (v >> 16) % 2 : 1 + (v >> 16) % 3;
                        st->hd[o + 3] = q || (v >> 24) % 2; memcpy(st->hd + o + 0x320, &w320, 4);
                    }
                }
                for (State *st : sts) memcpy(st->hd, cb, 16);
            }
            unsigned c0 = a.ncall; load(a); tlen = 0; run_op(kind, 0, arg); int32_t ra = op_ret; memcpy(tA, trace, tlen); unsigned la = tlen; save(a); calls += a.ncall - c0;
            load(b); tlen = 0; run_op(kind, 1, arg); int32_t rb = op_ret; memcpy(tB, trace, tlen); unsigned lb = tlen; save(b);
            checks++;
            if (ra != rb || la != lb || memcmp(tA, tB, la) || memcmp(&a, &b, sizeof a)) {
                tA[la] = tB[lb] = 0;
                printf("DIFFER scenario %u step %u op %d arg %d: ret %d / %d\n  mips:  %s\n  native:%s\n  globals", scn, k, kind, arg, ra, rb, tA, tB);
                for (int i = 0; i < NG; i++) printf(" %x/%x", (u32)a.gl[i], (u32)b.gl[i]);
                printf("\n");
                return 1;
            }
        }
    }
    printf("cri_adxlock: identical (2 x %u scenarios x %u ops, %lu ops, %lu syscalls compared; %lu server step pairs made whole)\n",
           scenarios, steps, checks, calls, npair);
    return 0;
}
