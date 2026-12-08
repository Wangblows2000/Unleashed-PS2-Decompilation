/* Host test of src/platform/dc_stackguard.c's guard checks (tests/asm_c/test_stackguard.sh builds it against a given
 * copy of the file, with stub KOS headers in tests/asm_c/stackguard_stub/).
 * For every (stack, guard word) breach position of NSTK registered stacks, in a forked child: overwrite that canary
 * word, then call dc_stack_check() until the breach is reported (dc_trace_dump runs on the report path) and record the
 * number of calls. Expected: detection within ceil(NSTK / RR) calls (RR 0 = the original all-stacks check: 1 call),
 * dc_stack_check_all() (if present) detects at its first call, and clean stacks are never reported (10^5 calls).
 * Prints the worst-case latency and the host time per dc_stack_check call. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

void dc_stack_register(uintptr_t lo, uintptr_t hi, const char *name, int id, int fill);
void dc_stack_check(const char *where);
void dc_stack_check_all(const char *where) __attribute__((weak));

#define NSTK 30
#define WORDS 1024          /* 4 KiB stacks */
#define GUARDW 64           /* GUARD 256 bytes */
static uint32_t *stk[NSTK];
static volatile int reported;
void dc_trace_dump(void) { reported = 1; }
static uintptr_t host_sp;
uintptr_t sg_host_sp(void) { return host_sp; }   /* the breached stack's end: the report's stack scan is empty */

static int calls_to_detect(int s, int k, int all, int limit) {
    fflush(stdout);
    pid_t p = fork();
    if (p == 0) {
        freopen("/dev/null", "w", stdout);
        stk[s][k] = 0x12345678u; host_sp = (uintptr_t)(stk[s] + WORDS);
        for (int n = 1; n <= limit; n++) {
            if (all) dc_stack_check_all("t"); else dc_stack_check("t");
            if (reported) _exit(n);
        }
        _exit(255);
    }
    int st; waitpid(p, &st, 0);
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}

int main(int argc, char **argv) {
    int rr = argc > 1 ? atoi(argv[1]) : 0, fail = 0, worst = 0;   /* stacks per call; 0 = all (original) */
    /* the breach report reads up to 0x50000 bytes below a stack (dc_stack_report's map of the KOS heap top): every
     * stack sits on top of its own zeroed pad */
    enum { PAD = 0x50000 / 4 + 1024 };
    uint32_t *arena = calloc((size_t)NSTK * (PAD + WORDS), 4);
    for (int i = 0; i < NSTK; i++) {
        stk[i] = arena + (size_t)i * (PAD + WORDS) + PAD;
        dc_stack_register((uintptr_t)stk[i], (uintptr_t)(stk[i] + WORDS), "ee", i + 2, 1);
    }
    int bound = rr ? (NSTK + rr - 1) / rr : 1;
    /* warm the round-robin cursor to every phase: breach positions x starting phases covered by the fork per case */
    for (int s = 0; s < NSTK; s++)
        for (int k = 0; k < GUARDW; k += (k < 4 || k > GUARDW - 5) ? 1 : 7) {
            int n = calls_to_detect(s, k, 0, 4 * bound);
            if (n < 1 || n > bound) { printf("FAIL stack %d word %d: detected after %d calls (bound %d)\n", s, k, n, bound); fail++; }
            if (n > worst) worst = n;
            if (dc_stack_check_all) {
                int m = calls_to_detect(s, k, 1, 1);
                if (m != 1) { printf("FAIL stack %d word %d: dc_stack_check_all -> %d\n", s, k, m); fail++; }
            }
            dc_stack_check("advance");   /* move the parent's round-robin cursor: children start at every phase */
        }
    /* words above the guard zone (live stack area) must never be reported */
    stk[3][GUARDW] = 0; stk[7][WORDS - 1] = 0;
    struct timespec t0, t1; clock_gettime(CLOCK_MONOTONIC, &t0);
    for (int n = 0; n < 100000; n++) dc_stack_check("clean");
    clock_gettime(CLOCK_MONOTONIC, &t1);
    if (reported) { printf("FAIL: clean stacks reported\n"); fail++; }
    double ns = ((t1.tv_sec - t0.tv_sec) * 1e9 + (t1.tv_nsec - t0.tv_nsec)) / 1e5;
    printf("stackguard: %d stacks, rr %d: worst detection latency %d calls (bound %d), all-stacks check %s, "
           "clean 1e5 calls ok, host %.1f ns/call; %s\n", NSTK, rr, worst, bound,
           dc_stack_check_all ? "first call" : "absent", ns, fail ? "FAIL" : "PASS");
    return fail != 0;
}
