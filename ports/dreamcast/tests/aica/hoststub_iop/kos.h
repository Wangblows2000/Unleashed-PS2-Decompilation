/* Host stub of the KOS surface src/aica/iop_env.c uses, on POSIX threads (tests/aica/host_iop_tick.c). KOS priorities
 * are recorded per thread (thd_set_prio), not enforced: the test checks the priority each piece of IOP code runs at. */
#ifndef HOSTSTUB_IOP_KOS_H
#define HOSTSTUB_IOP_KOS_H
#include <pthread.h>
#include <sched.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <time.h>
#include <errno.h>
#include <malloc.h>
#include <stdlib.h>
#define PRIO_DEFAULT 10
typedef int prio_t;
typedef struct { pthread_mutex_t m; } mutex_t;
#define MUTEX_INITIALIZER { PTHREAD_MUTEX_INITIALIZER }
static inline int mutex_lock(mutex_t *m) { return pthread_mutex_lock(&m->m); }
static inline int mutex_unlock(mutex_t *m) { return pthread_mutex_unlock(&m->m); }
typedef struct { int init, count; pthread_mutex_t m; pthread_cond_t c; } semaphore_t;
#define SEM_INITIALIZER(v) { 1, (v), PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER }
static inline int sem_init(semaphore_t *s, int v) {
    s->init = 1; s->count = v; pthread_mutex_init(&s->m, NULL); pthread_cond_init(&s->c, NULL); return 0; }
static inline int sem_signal(semaphore_t *s) {
    pthread_mutex_lock(&s->m); s->count++; pthread_cond_signal(&s->c); pthread_mutex_unlock(&s->m); return 0; }
static inline int sem_trywait(semaphore_t *s) {
    int r = -1; pthread_mutex_lock(&s->m); if (s->count > 0) { s->count--; r = 0; } pthread_mutex_unlock(&s->m);
    if (r) errno = EAGAIN;
    return r; }
static inline int sem_wait_timed(semaphore_t *s, unsigned ms) {   /* 0 = no timeout, as in KOS */
    struct timespec t; clock_gettime(CLOCK_REALTIME, &t);
    t.tv_sec += ms / 1000; t.tv_nsec += (long)(ms % 1000) * 1000000L; if (t.tv_nsec >= 1000000000L) { t.tv_sec++; t.tv_nsec -= 1000000000L; }
    int r = 0; pthread_mutex_lock(&s->m);
    while (s->count <= 0 && r == 0) r = ms ? pthread_cond_timedwait(&s->c, &s->m, &t) : pthread_cond_wait(&s->c, &s->m);
    if (s->count > 0) { s->count--; r = 0; }
    pthread_mutex_unlock(&s->m);
    if (r) { errno = ETIMEDOUT; return -1; }
    return 0; }
static inline int sem_wait(semaphore_t *s) { return sem_wait_timed(s, 0); }
static inline uint64_t timer_us_gettime64(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000u + (uint64_t)t.tv_nsec / 1000u; }
static inline uint64_t timer_ms_gettime64(void) { return timer_us_gettime64() / 1000u; }
typedef struct kthread { pthread_t t; volatile int prio; void *(*fn)(void *); void *arg; } kthread_t;
typedef struct { bool create_detached; size_t stack_size; prio_t prio; const char *label; bool disable_tls; } kthread_attr_t;
kthread_t *thd_get_current(void);
kthread_t *thd_create_ex(const kthread_attr_t *a, void *(*fn)(void *), void *arg);
static inline int thd_set_prio(kthread_t *k, prio_t p) { k->prio = p; return 0; }
static inline void thd_sleep(unsigned ms) { struct timespec t = { (time_t)(ms / 1000), (long)(ms % 1000) * 1000000L }; while (nanosleep(&t, &t) && errno == EINTR) ; }
static inline void thd_pass(void) { sched_yield(); }
#endif
