/* tests/mem/lzp/host.c: stand-in for KOS <arch/timer.h> */
#include <stdint.h>
#include <time.h>
static inline uint64_t timer_us_gettime64(void) {
    struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000u + (uint64_t)t.tv_nsec / 1000u;
}
