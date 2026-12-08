/* Validates the first-execution coverage trap (tests/mem/cov.c + covpatch.py) before it is used on the game:
 * patched functions must return the same results, each executed function is counted exactly once (also when two
 * threads run it), unexecuted ones are not counted, and re-execution costs nothing (no second trap). */
#include <kos.h>
#include <stdio.h>
#include <stdint.h>
#include <arch/timer.h>

uint32_t dc_cov_hits(void);
uint32_t dc_cov_bad(void);
void dc_mem_dump(void);
static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)

#define F(n) __attribute__((noipa)) int covf_##n(int x) { return x * (n + 3) + (x >> 1) - n; }
F(0) F(1) F(2) F(3) F(4) F(5) F(6) F(7) F(8) F(9) F(10) F(11)
__attribute__((noipa)) int covf_rec(int n) { return n <= 1 ? 1 : n * covf_rec(n - 1) % 1000003; }
__attribute__((noipa)) float covf_fp(float a, float b) { return a * b + 0.5f; }
static int ref(int n, int x) { return x * (n + 3) + (x >> 1) - n; }

static volatile int thr_sum, sink;
static void *thr(void *a) {
    int s = 0;
    for (int i = 0; i < 2000; i++) { s += covf_6(i) + covf_7(i); if ((i & 63) == 0) thd_pass(); }
    thr_sum += s;
    return a;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    printf("COVTEST START\n");
    int ok = 1;
    int (*const fs[12])(int) = { covf_0, covf_1, covf_2, covf_3, covf_4, covf_5, covf_6, covf_7, covf_8, covf_9, covf_10, covf_11 };
    uint32_t h0 = dc_cov_hits();
    for (int n = 0; n < 6; n++) for (int x = -50; x < 50; x++) if (fs[n](x) != ref(n, x)) ok = 0;
    CHECK("results_after_trap", ok, "mismatch");
    CHECK("count_six", dc_cov_hits() - h0 == 6, "hits %lu", (unsigned long)(dc_cov_hits() - h0));
    CHECK("recursion", covf_rec(10) == 3628800 % 1000003, "rec %d", covf_rec(10));
    CHECK("fp_args", covf_fp(2.0f, 3.0f) == 6.5f, "fp");
    uint32_t h1 = dc_cov_hits();
    kthread_t *t1 = thd_create(0, thr, NULL), *t2 = thd_create(0, thr, NULL);
    thd_join(t1, NULL); thd_join(t2, NULL);
    int s = 0; for (int i = 0; i < 2000; i++) s += ref(6, i) + ref(7, i);
    CHECK("threads_results", thr_sum == 2 * s, "sum %d want %d", thr_sum, 2 * s);
    CHECK("threads_count_once", dc_cov_hits() - h1 == 2, "hits %lu", (unsigned long)(dc_cov_hits() - h1));
    /* cost: first call (trap) vs later calls */
    uint64_t t0 = timer_ns_gettime64(); sink = covf_9(1); uint64_t t_first = timer_ns_gettime64() - t0;
    t0 = timer_ns_gettime64(); for (int i = 0; i < 1000; i++) sink += covf_9(i); uint64_t t_next = (timer_ns_gettime64() - t0) / 1000;
    printf("INFO trap first call %lu ns, later calls %lu ns (emulator)\n", (unsigned long)t_first, (unsigned long)t_next);
    CHECK("unexecuted_not_counted", dc_cov_hits() == h0 + 6 + 2 + 2 + 1, "hits %lu", (unsigned long)dc_cov_hits());
    CHECK("no_bad_traps", dc_cov_bad() == 0, "bad %lu", (unsigned long)dc_cov_bad());
    dc_mem_dump();
    printf("COVTEST DONE %d\n", fails);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
