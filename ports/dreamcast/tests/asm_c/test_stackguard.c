/* Host test of src/platform/dc_stackguard.c's guard checks (tests/asm_c/test_stackguard.sh builds it against a given
 * copy of the file, with stub KOS headers in tests/asm_c/stackguard_stub/).
 * For every (stack, guard word) breach position of NSTK registered stacks (the last one shorter than the guard, so
 * the whole stack is guard), in a forked child: overwrite that canary word, then call dc_stack_check() until the
 * breach is reported (dc_trace_dump runs on the report path) and record the number of calls, with the caller's sp
 *   out  - outside every registered stack,
 *   for  - inside another stack (another thread running),
 *   own  - inside the breached stack (its thread running), after clean calls from other threads that fill the
 *          own-stack cache with colliding entries,
 *   shuf - as own, after an unregister/register that moves stacks to other slots (stale cache indices).
 * Expected: out/for within ceil(NSTK / RR) calls (RR 0 = the original all-stacks check: 1 call); own/shuf at the
 * first call when the file checks the caller's own stack (argv[2] = 1), else within the same bound;
 * dc_stack_check_all() (if present) at its first call; clean stacks never reported (10^5 calls, sp out and own).
 * Prints the worst latency per mode and the host time per clean dc_stack_check call (sp out of every stack: the
 * own-stack range scan misses; sp in a stack: the cache hits). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

void dc_stack_register(uintptr_t lo, uintptr_t hi, const char *name, int id, int fill);
void dc_stack_unregister(uintptr_t lo);
void dc_stack_check(const char *where);
void dc_stack_check_all(const char *where) __attribute__((weak));

struct kthread { int tid; const char *label; void *stack; uint32_t stack_size; };
#define NTHR 16             /* > the own-stack cache's 8 slots: hash collisions */
static struct kthread thr[NTHR];
struct kthread *sg_stub_cur = &thr[0];

#define NSTK 30
#define WORDS 1024          /* 4 KiB stacks */
#define SHORTW 40           /* the last stack: shorter than the guard (the guard check's tail path) */
#define GUARDW 64           /* GUARD 256 bytes */
static uint32_t *stk[NSTK];
static int words(int s) { return s == NSTK - 1 ? SHORTW : WORDS; }
static int gw(int s) { return words(s) < GUARDW ? words(s) : GUARDW; }
static volatile int reported;
void dc_trace_dump(void) { reported = 1; }
static uintptr_t host_sp;
uintptr_t sg_host_sp(void) { return host_sp; }
static void run_as(int s, int t) { sg_stub_cur = &thr[t % NTHR]; host_sp = (uintptr_t)(stk[s] + words(s) - 8); }

enum { M_OUT, M_FOR, M_OWN, M_SHUF, M_ALL, NMODE };
static const char *mname[NMODE] = { "out", "for", "own", "shuf", "all" };

static int calls_to_detect(int s, int k, int mode, int limit) {
    fflush(stdout);
    pid_t p = fork();
    if (p == 0) {
        freopen("/dev/null", "w", stdout);
        if (mode == M_OWN || mode == M_SHUF) {
            /* other threads (their own stacks) first; on the host thread s+8 shares thread s's cache slot, and
             * "thread s+16" is thread s itself on another stack (a stale entry for the same thread) */
            for (int d = 1; d <= 3; d++) { run_as((s + d * 7) % NSTK, s + 8 * d); dc_stack_check("other"); }
            run_as(s, s); dc_stack_check("warm");
            if (mode == M_SHUF) {   /* stack 0 leaves and returns: the last slot's stack moves, slot numbers shift */
                dc_stack_unregister((uintptr_t)stk[0]);
                dc_stack_register((uintptr_t)stk[0], (uintptr_t)(stk[0] + words(0)), "ee", 2, 0);
            }
            if (reported) _exit(254);
        } else if (mode == M_FOR) run_as((s + 1) % NSTK, s + 1);
        else { host_sp = (uintptr_t)(stk[s] + words(s)); sg_stub_cur = &thr[s % NTHR]; }   /* the stack's end */
        stk[s][k] = 0x12345678u;
        for (int n = 1; n <= limit; n++) {
            if (mode == M_ALL) dc_stack_check_all("t"); else dc_stack_check("t");
            if (reported) _exit(n);
        }
        _exit(255);
    }
    int st; waitpid(p, &st, 0);
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}

static double ns_per_call(int n) {
    struct timespec t0, t1; clock_gettime(CLOCK_MONOTONIC, &t0);
    for (int i = 0; i < n; i++) dc_stack_check("clean");
    clock_gettime(CLOCK_MONOTONIC, &t1);
    return ((t1.tv_sec - t0.tv_sec) * 1e9 + (t1.tv_nsec - t0.tv_nsec)) / n;
}

int main(int argc, char **argv) {
    int rr = argc > 1 ? atoi(argv[1]) : 0;   /* stacks per call; 0 = all (original) */
    int own = argc > 2 ? atoi(argv[2]) : 0;  /* the file checks the caller's own stack on every call */
    int fail = 0, worst[NMODE] = { 0 }, cases = 0;
    for (int t = 0; t < NTHR; t++) thr[t].tid = t + 1, thr[t].label = "host";
    /* the breach report reads up to 0x50000 bytes below a stack (dc_stack_report's map of the KOS heap top): every
     * stack sits on top of its own zeroed pad */
    enum { PAD = 0x50000 / 4 + 1024 };
    uint32_t *arena = calloc((size_t)NSTK * (PAD + WORDS), 4);
    for (int i = 0; i < NSTK; i++) {
        stk[i] = arena + (size_t)i * (PAD + WORDS) + PAD;
        dc_stack_register((uintptr_t)stk[i], (uintptr_t)(stk[i] + words(i)), "ee", i + 2, 1);
    }
    int bound = rr ? (NSTK + rr - 1) / rr : 1;
    for (int s = 0; s < NSTK; s++)
        for (int k = 0; k < gw(s); k++) {
            for (int m = 0; m < NMODE; m++) {
                if (m == M_ALL && !dc_stack_check_all) continue;
                int b = m == M_ALL || (own && (m == M_OWN || m == M_SHUF)) ? 1 : bound;
                int n = calls_to_detect(s, k, m, 4 * bound);
                if (n < 1 || n > b) {
                    if (fail < 20) printf("FAIL stack %d word %d sp %s: detected after %d calls (bound %d)\n", s, k,
                                          mname[m], n, b);
                    fail++;
                }
                if (n > worst[m]) worst[m] = n;
                cases++;
            }
            /* move the parent's round-robin cursor: children start at every phase */
            host_sp = 0; dc_stack_check("advance");
        }
    /* words above the guard zone (live stack area) must never be reported */
    stk[3][GUARDW] = 0; stk[7][WORDS - 1] = 0;
    host_sp = 0;
    double ns_out = ns_per_call(1000000);
    run_as(3, 3);
    double ns_own = ns_per_call(1000000);
    if (reported) { printf("FAIL: clean stacks reported\n"); fail++; }
    printf("stackguard: %d stacks (1 short), rr %d, own-stack check %s: %d cases, worst detection latency (calls) "
           "out %d for %d own %d shuf %d (bound %d), all-stacks check %s; clean 2e6 calls ok; host ns/call: sp out "
           "%.1f, sp in a stack %.1f; %s\n", NSTK, rr, own ? "yes" : "no", cases, worst[M_OUT], worst[M_FOR],
           worst[M_OWN], worst[M_SHUF], bound, dc_stack_check_all ? (worst[M_ALL] == 1 ? "first call" : "LATE") : "absent",
           ns_out, ns_own, fail ? "FAIL" : "PASS");
    return fail != 0;
}
