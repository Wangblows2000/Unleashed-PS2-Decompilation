/* host stand-in for KOS <arch/timer.h> (tests/dma/walk_eq.c builds dc_ps2hw.c on the host).  TEST ONLY. */
#ifndef WALK_EQ_TIMER_H
#define WALK_EQ_TIMER_H
#include <stdint.h>
static inline uint64_t timer_ms_gettime64(void) { return 0; }
static inline uint64_t timer_ns_gettime64(void) { return 0; }
#endif
