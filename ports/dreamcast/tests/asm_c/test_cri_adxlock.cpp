// Differential test: native CRI ADXPS2 lock / unlock (src/platform/cri_adxlock_dc.c) against the translated MIPS
// (gamelink's mips2c output of func_006A4CF0 / 4D78 / 54E8 / 5550 and the EE syscall stubs 0x658150 / 6580F0 /
// 658160 / 6581D0 / 6581F0). Both run on a stack in the low 2 GiB (the translation keeps addresses in u32) against the
// PS2 globals mapped at their original addresses, with one EE thread model behind ps2_syscall (translated stubs) and
// dc_ps2k_thread_call (native). Every syscall (number, arguments, result) goes to a trace; inside each syscall the
// model may change the globals and thread states the code reads afterwards (other EE threads run there), driven by a
// PRNG keyed on the call index, so both variants see the same changes only if they make the same calls in the same
// order. Compared after every top-level call: return value, trace, the 5 globals. Build/run: test_cri_adxlock.sh.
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
volatile u32 dc_mips_argsp;
}

static const u32 G[5] = { 0x784D20, 0x784CF0, 0x784D78, 0x78C610, 0x78C614 };   // NEST LPRIO SRVTID SVPRIO SVTID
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
static void perturb(void) {   // other EE threads ran inside this syscall
    uint64_t s = (uint64_t)seed_scn * 0x9E3779B97F4A7C15ull + ncall * 0xD1B54A32D192ED03ull + 1;
    for (int k = 0; k < 3; k++) nxt(s);
    unsigned r = (unsigned)nxt(s);
    if (r % 7 == 0) g(r / 7 % 5) = (int32_t)(nxt(s) % 5) - 1;               // a global changes (-1..3)
    if (r % 11 == 0) { int t = 1 + (int)(nxt(s) % (NT - 1)); static const int st[] = { 1, 2, 4, 8, 0xC, 0x10, 0 }; if (t != cur) status[t] = st[nxt(s) % 7]; }
}
static u32 *host_ptr(u32 p) { return (u32 *)(uintptr_t)p; }   // stacks and globals are below 2 GiB
static u32 sysc(int n, u32 a0, u32 a1) {
    int32_t r;
    switch (n) {
    case 0x2F: r = cur; break;
    case 0x29: { int id = a0 ? (int)a0 : cur; if (!valid(id) || (int32_t)a1 < 0 || (int32_t)a1 > 127) { r = -1; break; } r = prio[id]; prio[id] = (int)a1; break; }
    case 0x30: { int id = a0 ? (int)a0 : cur; if (!valid(id)) { r = -1; break; }
        u32 *st = host_ptr(a1); for (int i = 0; i < 12; i++) st[i] = 0xA5A50000u + (u32)i; st[0] = (u32)status[id]; st[7] = (u32)prio[id]; r = status[id]; break; }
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

// ---- run one top-level op on the low stack ----
static ucontext_t main_ctx, op_ctx;
static int op_kind, op_native; static int32_t op_arg, op_ret;
static void op_entry(void) {
    if (op_native) {
        switch (op_kind) { case 0: op_ret = dc_cri_adxps2_lock(); break; case 1: op_ret = dc_cri_adxps2_unlock(); break;
        case 2: op_ret = dc_cri_adxps2_resume_srv(op_arg); break; default: op_ret = dc_cri_adxps2_suspend_srv(op_arg); }
    } else {
        u32 j = 0xDEAD0000u;   // the translated callees' unused argument registers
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

struct State { int cur, prio[NT], status[NT]; int32_t gl[5]; unsigned ncall; };
static void save(State &s) { s.cur = cur; memcpy(s.prio, prio, sizeof prio); memcpy(s.status, status, sizeof status); for (int i = 0; i < 5; i++) s.gl[i] = g(i); s.ncall = ncall; }
static void load(const State &s) { cur = s.cur; memcpy(prio, s.prio, sizeof prio); memcpy(status, s.status, sizeof status); for (int i = 0; i < 5; i++) g(i) = s.gl[i]; ncall = s.ncall; }

int main(int argc, char **argv) {
    unsigned scenarios = argc > 1 ? (unsigned)atoi(argv[1]) : 20000, steps = argc > 2 ? (unsigned)atoi(argv[2]) : 40;
    if (mmap((void *)0x784000, 0x10000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)0x784000) { perror("map globals"); return 2; }
    low_stack = (char *)mmap(NULL, 1 << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (low_stack == MAP_FAILED) { perror("low stack"); return 2; }
    static char tA[1 << 16], tB[1 << 16];
    unsigned long checks = 0, calls = 0;   // calls: syscalls made by the MIPS variant
    for (unsigned scn = 0; scn < scenarios; scn++) {
        seed_scn = scn; rng = 0x1234567ull + scn * 7919ull; nxt(rng);
        State s0; memset(&s0, 0, sizeof s0);
        for (int t = 1; t < NT; t++) { static const int st[] = { 1, 2, 4, 8, 0xC, 0x10, 0, 2, 4 }; s0.status[t] = st[nxt(rng) % 9]; s0.prio[t] = (int)(nxt(rng) % 128); }
        s0.cur = 1 + (int)(nxt(rng) % (NT - 1)); s0.status[s0.cur] = 1;
        s0.gl[0] = (int32_t)(nxt(rng) % 4) - (nxt(rng) % 8 == 0);              // nest: -1..3, mostly 0..3
        s0.gl[1] = (int32_t)(nxt(rng) % 128); s0.gl[2] = (int32_t)(nxt(rng) % NT) - (nxt(rng) % 16 == 0);   // server tid: -1..7
        s0.gl[3] = (int32_t)(nxt(rng) % 130) - 1; s0.gl[4] = (int32_t)(nxt(rng) % NT);
        State a = s0, b = s0;
        for (unsigned k = 0; k < steps; k++) {
            int kind = (int)(nxt(rng) % 10); kind = kind < 4 ? 0 : kind < 8 ? 1 : kind == 8 ? 2 : 3;
            int32_t arg = (int32_t)(nxt(rng) % (NT + 1)) - 1;
            unsigned c0 = a.ncall; load(a); tlen = 0; run_op(kind, 0, arg); int32_t ra = op_ret; memcpy(tA, trace, tlen); unsigned la = tlen; save(a); calls += a.ncall - c0;
            load(b); tlen = 0; run_op(kind, 1, arg); int32_t rb = op_ret; memcpy(tB, trace, tlen); unsigned lb = tlen; save(b);
            checks++;
            if (ra != rb || la != lb || memcmp(tA, tB, la) || memcmp(&a, &b, sizeof a)) {
                tA[la] = tB[lb] = 0;
                printf("DIFFER scenario %u step %u op %d arg %d: ret %d / %d\n  mips:  %s\n  native:%s\n  globals %d %d %d %d %d / %d %d %d %d %d\n",
                       scn, k, kind, arg, ra, rb, tA, tB, a.gl[0], a.gl[1], a.gl[2], a.gl[3], a.gl[4], b.gl[0], b.gl[1], b.gl[2], b.gl[3], b.gl[4]);
                return 1;
            }
        }
    }
    printf("cri_adxlock: identical (%u scenarios x %u ops, %lu ops, %lu syscalls compared)\n", scenarios, steps, checks, calls);
    return 0;
}
