/* Minimal KOS stand-ins for the host build of src/platform/dc_ps2k_thread.c (tests/asm_c/test_ps2k_thread.sh).
 * Single host thread: irq masking is a no-op, sem_wait returns at once (the "blocked" EE thread continues), the
 * calling context is chosen by the test (sg_cur_k, sg_in_int), thd_exit and dc_ps2k_fatal longjmp to the driver. */
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#define PRIO_DEFAULT 10
typedef struct kthread { int tid; int prio; } kthread_t;
typedef struct { bool create_detached; size_t stack_size; void *stack_ptr; int prio; const char *label; } kthread_attr_t;
typedef struct { int count; } semaphore_t;
extern kthread_t *sg_cur_k;
extern int sg_in_int;
static inline kthread_t *thd_get_current(void) { return sg_cur_k; }
kthread_t *thd_create_ex(const kthread_attr_t *a, void *(*f)(void *), void *p);
int thd_destroy(kthread_t *k);
_Noreturn void thd_exit(void *rv);
static inline int sem_init(semaphore_t *s, int c) { s->count = c; return 0; }
static inline int sem_destroy(semaphore_t *s) { (void)s; return 0; }
static inline int sem_signal(semaphore_t *s) { s->count++; return 0; }
static inline int sem_wait(semaphore_t *s) { if (s->count > 0) s->count--; return 0; }
typedef int irq_mask_t;
static inline int irq_disable(void) { return 0; }
static inline void irq_restore(int o) { (void)o; }
static inline int irq_inside_int(void) { return sg_in_int; }
