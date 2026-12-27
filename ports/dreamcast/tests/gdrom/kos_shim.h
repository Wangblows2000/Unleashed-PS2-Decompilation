/* The KOS names src/platform/cri_adxf_dc.c uses, on pthreads (tests/gdrom/adxf_async_host.c; adxf_async_host.sh makes the kos/ headers of it) */
#pragma once
#define _GNU_SOURCE
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
typedef pthread_mutex_t mutex_t; typedef pthread_cond_t condvar_t; typedef sem_t semaphore_t;
typedef struct kthread { pthread_t t; } kthread_t;
typedef struct { bool create_detached; uint32_t stack_size; void *stack_ptr; int prio; const char *label; } kthread_attr_t;
enum { MUTEX_TYPE_NORMAL, PRIO_DEFAULT = 10, PRIO_MAX = 4096 };
static inline void k_until(struct timespec *t, unsigned ms) { clock_gettime(CLOCK_REALTIME, t); t->tv_sec += ms / 1000; t->tv_nsec += ms % 1000 * 1000000l; if (t->tv_nsec >= 1000000000l) { t->tv_sec++; t->tv_nsec -= 1000000000l; } }
static inline int k_mutex_init(mutex_t *m, int k) { (void)k; return pthread_mutex_init(m, NULL); }
#define mutex_init k_mutex_init
#define mutex_lock pthread_mutex_lock
#define mutex_unlock pthread_mutex_unlock
#define mutex_trylock pthread_mutex_trylock
#define cond_init(c) pthread_cond_init(c, NULL)
#define cond_wait pthread_cond_wait
#define cond_broadcast pthread_cond_broadcast
static inline int k_sem_init(semaphore_t *s, int n) { return (sem_init)(s, 0, (unsigned)n); }
#define sem_init k_sem_init
#define sem_signal sem_post
static inline int sem_wait_timed(semaphore_t *s, unsigned ms) { struct timespec t; k_until(&t, ms); int r; while ((r = sem_timedwait(s, &t)) && errno == EINTR) ; return r; }
extern __thread kthread_t *k_self;
kthread_t *thd_create_ex(const kthread_attr_t *a, void *(*fn)(void *), void *arg);
static inline kthread_t *thd_get_current(void) { return k_self; }
static inline int thd_set_prio(kthread_t *t, int p) { (void)t; (void)p; return 0; }
#define thd_pass sched_yield
static inline void thd_sleep(unsigned ms) { usleep(ms * 1000); }
static inline uint64_t timer_us_gettime64(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000u + (uint64_t)t.tv_nsec / 1000u; }
static inline uint64_t timer_ms_gettime64(void) { return timer_us_gettime64() / 1000; }
