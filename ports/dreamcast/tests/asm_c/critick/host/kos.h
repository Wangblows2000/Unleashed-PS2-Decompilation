#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
typedef struct { int x; } mutex_t; typedef struct { int x; } condvar_t; typedef struct { int x; } semaphore_t; typedef struct kthread kthread_t;
typedef struct { int create_detached; size_t stack_size; void *stack_ptr; int prio; const char *label; } kthread_attr_t;
#define MUTEX_INITIALIZER { 0 }
#define COND_INITIALIZER { 0 }
#define SEM_INITIALIZER(n) { n }
#define PRIO_DEFAULT 10
static inline int mutex_lock(mutex_t *m) { (void)m; return 0; }
static inline int mutex_unlock(mutex_t *m) { (void)m; return 0; }
static inline int cond_broadcast(condvar_t *c) { (void)c; return 0; }
int cond_wait(condvar_t *c, mutex_t *m);          /* runs the stream worker once */
static inline int sem_signal(semaphore_t *s) { s->x++; return 0; }
static inline int sem_wait_timed(semaphore_t *s, int ms) { (void)s; (void)ms; return 0; }
uint64_t timer_ms_gettime64(void); uint64_t timer_us_gettime64(void);
static inline int irq_disable(void) { return 0; }
static inline void irq_restore(int o) { (void)o; }
kthread_t *thd_create_ex(const kthread_attr_t *, void *(*)(void *), void *);
#define _arch_dreamcast 1
