/* printf / puts while ANOTHER thread holds newlib's stdout lock (tests/asm_c/dbgio/stdout_lock.sh): from the vblank interrupt (CASE 1), from
 * a trap exception (CASE 2), from a thread with interrupts masked (CASE 3).  With ld --wrap of printf and puts (dc_dbgio.c) all three return
 * and nobody else runs in the masked stretch; without it none of them returns (measured 2026-12-27, Flycast). */
#include <kos.h>
#include <kos/dbgio.h>
#include <arch/irq.h>
#include <dc/vblank.h>
#include <stdio.h>
#include <string.h>
#include <sys/lock.h>
int dc_dbgio_init(void);
#define TRAP 0xC5
static volatile int held, go, done;
static volatile uint32_t ran;
static char big[700];
static void say(const char *s) { dbgio_write_str(s); dbgio_flush(); }
static void *holder(void *p) {
    (void)p;
    __lock_acquire_recursive(stdout->_lock);   /* what vfprintf takes (newlib _newlib_flockfile_start) */
    held = 1;
    for (;;) { ran++; thd_pass(); }            /* ready all the time: whoever gives the CPU away lets it run */
    return NULL;
}
static void body(void) {
    say("LOCK before\n");
    int n = printf("LOCK printf %d %s\n", 42, "text"), m = puts("LOCK puts");
    int b1 = printf("%.510s\n", big), b2 = printf("%.511s\n", big), b3 = printf("%s\n", big);   /* 511, 512, 700 bytes and the end of the line */
    char t[96]; snprintf(t, sizeof t, "LOCK after %d %d %d %d %d\n", n, m, b1, b2, b3);
    say(t);
}
static void vbl(uint32_t c, void *d) { (void)c; (void)d; if (go && !done) { body(); done = 1; } }
static void trap(irq_t c, irq_context_t *x, void *d) { (void)c; (void)x; (void)d; body(); done = 1; }
int main(void) {
    dc_dbgio_init();
    printf("LOCK start case %d\n", CASE); fflush(stdout);
    memset(big, 'x', sizeof big - 1);
    vblank_handler_add(vbl, NULL);
    irq_set_handler(IRQ_TRAP_CODE(TRAP), trap, NULL);
    thd_create(1, holder, NULL);
    while (!held) thd_sleep(1);
    if (CASE == 1) { go = 1; while (!done) thd_pass(); }
    if (CASE == 2) __asm__ volatile("trapa %0" :: "i"(TRAP) : "memory");
    if (CASE == 3) {
        const int o = irq_disable();
        const uint32_t r0 = ran;
        printf("LOCK masked\n"); puts("LOCK masked puts");
        const uint32_t r1 = ran;
        irq_restore(o);
        char t[64]; snprintf(t, sizeof t, "LOCK other thread ran %lu times\n", (unsigned long)(r1 - r0));
        say(t);
    }
    say("LOCK DONE\n");
    for (;;) thd_sleep(1000);
}
