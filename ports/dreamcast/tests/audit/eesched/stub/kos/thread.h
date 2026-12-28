#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef int prio_t;
enum { STATE_ZOMBIE = 0, STATE_RUNNING = 1, STATE_READY = 2, STATE_WAIT = 3 };
typedef struct kthread {
    int state; void *wait_obj; const char *wait_msg; long wseq; int prio, real_prio;
    struct { uint32_t pc, pr; } context; const char *label; int co;
} kthread_t;
typedef struct kthread_attr { bool create_detached; size_t stack_size; void *stack_ptr; prio_t prio; const char *label; } kthread_attr_t;
#define PRIO_DEFAULT 10
extern kthread_t *thd_current;
kthread_t *thd_get_current(void);
kthread_t *thd_create_ex(const kthread_attr_t *a, void *(*f)(void *), void *p);
int thd_destroy(kthread_t *k);
void thd_exit(void *r) __attribute__((noreturn));
