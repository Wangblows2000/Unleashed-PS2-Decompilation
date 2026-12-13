#pragma once
#include <stdint.h>
void dc_stack_register(uintptr_t lo, uintptr_t hi, const char *name, int id, int fill);
void dc_stack_unregister(uintptr_t lo);
void dc_stack_guard_main(void);
void dc_stack_report(void);
void dc_stack_check(const char *where);       /* hot paths: DC_STACK_RR stacks per call, round robin */
void dc_stack_check_all(const char *where);   /* every stack */
int dc_stack_is_registered(uintptr_t lo);      /* 1: [lo, ...) is a registered (canary-filled) stack */
#ifdef _arch_dreamcast
#include <kos/thread.h>
/* Platform thread whose stack is allocated, canary-filled and registered before the thread exists (dc_stackguard.c):
 * the guard checks cover it and every STK report shows its high water. For threads that never exit (KOS does not own
 * or free such a stack). Weak: test ELFs without dc_stackguard.c get a plain thd_create_ex. */
kthread_t *dc_thd_create_guarded(const kthread_attr_t *attr, void *(*fn)(void *), void *arg) __attribute__((weak));
static inline kthread_t *dc_thd_create(const kthread_attr_t *attr, void *(*fn)(void *), void *arg) {
    return dc_thd_create_guarded ? dc_thd_create_guarded(attr, fn, arg) : thd_create_ex(attr, fn, arg);
}
#endif
