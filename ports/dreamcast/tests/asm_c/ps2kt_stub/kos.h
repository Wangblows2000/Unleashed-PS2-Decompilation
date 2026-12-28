/* Minimal KOS stand-ins for the host build of src/platform/dc_ps2k_thread.c (tests/asm_c/test_ps2k_thread.sh).
 * Single host thread: irq masking is a no-op, sem_wait returns at once (the "blocked" EE thread continues), the
 * calling context is chosen by the test (sg_cur_k, sg_in_int), thd_exit and dc_ps2k_fatal longjmp to the driver.
 * Also the fields / APIs the module gained since (KOS mutex holder, kthread state / wait_obj / context, thd_current);
 * built with -DDC_EESCHED_HOST: the asynchronous-preemption hook is the driver's dc_host_async_inject (refuses). */
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#define PRIO_DEFAULT 10
enum { STATE_ZOMBIE = 0, STATE_RUNNING = 1, STATE_READY = 2, STATE_WAIT = 3 };
typedef struct kthread { int tid; int prio, real_prio; int state; void *wait_obj; struct { uint32_t pc, pr; } context; } kthread_t;
typedef struct { bool create_detached; size_t stack_size; void *stack_ptr; int prio; const char *label; } kthread_attr_t;
typedef struct { int count; } semaphore_t;
typedef struct kos_mutex { unsigned type; struct kthread *holder; int count; } mutex_t;
extern kthread_t *sg_cur_k;
extern int sg_in_int;
extern volatile uint32_t dc_mips_argsp;
extern volatile uint32_t dc_wide_hi[4];
extern uint32_t dc_ee_sa;
int dc_host_async_inject(int id, kthread_t *k);
static inline kthread_t *thd_get_current(void) { return sg_cur_k; }
kthread_t *thd_create_ex(const kthread_attr_t *a, void *(*f)(void *), void *p);
int thd_destroy(kthread_t *k);
_Noreturn void thd_exit(void *rv);
static inline int sem_init(semaphore_t *s, int c) { s->count = c; return 0; }
static inline int sem_destroy(semaphore_t *s) { (void)s; return 0; }
static inline int sem_signal(semaphore_t *s) { s->count++; return 0; }
static inline int sem_wait(semaphore_t *s) { if (s->count > 0) s->count--; return 0; }
typedef int irq_mask_t;
#ifdef PS2KT_IRQ_HOOK   /* test_ps2k_lzirq.c: a function of its own, as GCC keeps KOS's; the interrupt that comes just before the mask, unseen by the compiler */
static __attribute__((noinline)) int irq_disable(void) {
    __asm__ volatile("push %%rbp\n\tmov %%rsp, %%rbp\n\tsub $256, %%rsp\n\tand $-16, %%rsp\n\tcall ps2kt_irq\n\tmov %%rbp, %%rsp\n\tpop %%rbp"
        : : : "memory", "cc", "rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11");
    return 0;
}
#else
static inline int irq_disable(void) { return 0; }
#endif
static inline void irq_restore(int o) { (void)o; }
static inline int irq_inside_int(void) { return sg_in_int; }
static inline void thd_schedule(bool f) { (void)f; }
#define thd_current (sg_cur_k)
