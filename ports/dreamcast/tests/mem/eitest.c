/* DI/EI emulation test (src/platform/dc_ps2kernel.c, src/mem/ps2_eie_per_thread.patch; docs/MEMORY_FIT.md section 13).
 * On the EE, Status.EIE is part of each thread's context, as SR is for a KOS thread. Scenario of the in-game
 * "paged fault with interrupts masked" fatal: thread M executes DI and blocks inside it (a kernel service waits),
 * thread B runs its own DI/EI critical section, M resumes and executes EI. M must end unmasked.
 * eitest_old.elf includes the tree's dc_ps2kernel.c (EI_SRC; the per-thread EIE patch is integrated, so all checks must
 * pass; the pre-patch global EIE flag left M masked for good). No FULLMMU needed.
 * Serial: "TEST <name> PASS|FAIL", "EITEST DONE <fails>". */
#include EI_SRC
#include <kos/sem.h>
#include <kos/thread.h>

int dc_ps2k_intc(int n, int32_t num, const uint32_t *a, uint32_t *r) { (void)n; (void)num; (void)a; (void)r; return 0; }
int dc_ps2k_thread(int n, int32_t num, const uint32_t *a, uint32_t *r) { (void)n; (void)num; (void)a; (void)r; return 0; }
int dc_ps2k_sys(int n, int32_t num, const uint32_t *a, uint32_t *r) { (void)n; (void)num; (void)a; (void)r; return 0; }
void dc_stack_check(const char *where) { (void)where; }
void dc_trace_dump(void) {}

static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)

static int masked(void) { uint32_t sr; __asm__ volatile("stc sr, %0" : "=r"(sr)); return (sr & 0xF0u) != 0; }
static int eie(void) { return (ps2_cop0_status() >> 16) & 1; }

static semaphore_t go_b, go_m;
static volatile int b_eie, b_masked_in_di, b_masked_after_ei;
static void *thread_b(void *p) {
    (void)p;
    sem_wait(&go_b);
    b_eie = eie();                                     /* B's own EIE while M sits in DI */
    ps2_di(); b_masked_in_di = masked();
    ps2_ei(); b_masked_after_ei = masked();
    sem_signal(&go_m);
    return NULL;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    printf("EITEST START\n");
    CHECK("initial_enabled", eie() && !masked(), "eie %d masked %d", eie(), masked());
    ps2_di();
    CHECK("di_masks", !eie() && masked(), "eie %d masked %d", eie(), masked());
    ps2_di(); ps2_ei();                                /* EE: no nesting count, EI enables */
    CHECK("di_di_ei_enabled", eie() && !masked(), "eie %d masked %d", eie(), masked());
    ps2_cop0_set_status(0x00000001u);
    CHECK("mtc0_status_di", !eie() && masked(), "eie %d masked %d", eie(), masked());
    ps2_cop0_set_status(0x00010001u);
    CHECK("mtc0_status_ei", eie() && !masked(), "eie %d masked %d", eie(), masked());

    sem_init(&go_b, 0); sem_init(&go_m, 0);
    kthread_t *b = thd_create(0, thread_b, NULL);
    ps2_di();                                          /* M enters DI ... */
    sem_signal(&go_b);
    sem_wait(&go_m);                                   /* ... and blocks inside it: B runs */
    CHECK("other_thread_eie_own", b_eie == 1, "B saw EIE %d while M was in DI", b_eie);
    CHECK("other_thread_di_masks", b_masked_in_di == 1, "B's DI did not mask B");
    CHECK("other_thread_ei_unmasks", b_masked_after_ei == 0, "B still masked after EI");
    CHECK("blocked_thread_still_in_di", !eie() && masked(), "M after the wait: eie %d masked %d", eie(), masked());
    ps2_ei();
    CHECK("blocked_thread_ei_unmasks", eie() && !masked(), "M after EI: eie %d masked %d (masked for good)", eie(), masked());
    ps2_di(); ps2_ei();
    CHECK("no_leak_after_pair", eie() && !masked(), "M after DI/EI: eie %d masked %d", eie(), masked());
    thd_join(b, NULL);
    irq_enable();                                      /* old code: leave the test unmasked for the exit path */
    printf("EITEST DONE %d\nUNLEASHED-DC: exit\n", fails);
    return 0;
}
