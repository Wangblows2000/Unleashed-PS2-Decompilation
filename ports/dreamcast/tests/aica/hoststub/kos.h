/* Host stub of the KOS surface src/aica/aica_sd.c uses (tests/aica/host_upload_eq.c defines the functions). */
#ifndef HOSTSTUB_KOS_H
#define HOSTSTUB_KOS_H
#include <stdint.h>
#include <stddef.h>
static inline int irq_disable(void) { return 0; }
static inline void irq_restore(int o) { (void)o; }
typedef struct { int x; } mutex_t;          /* src/aica/aica_sd.c lending lock (single-threaded tests) */
#define MUTEX_INITIALIZER { 0 }
static inline int mutex_lock(mutex_t *m) { (void)m; return 0; }
static inline int mutex_unlock(mutex_t *m) { (void)m; return 0; }
uint64_t timer_us_gettime64(void);
void timer_spin_delay_us(unsigned us);
#endif
