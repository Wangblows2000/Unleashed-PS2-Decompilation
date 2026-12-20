/* dc_nowms.h: (uint32_t)((sec * 1000000000 + nsec) / 1000000) for nsec < 1e9, with a 32-bit division by a constant
 * (a multiply) instead of the 64-bit one. src/mem/dc_vmem.c now_ms; host proof tests/mem/nowms_host.c. */
#ifndef DC_NOWMS_H
#define DC_NOWMS_H
#include <stdint.h>
static inline uint32_t dc_nowms(uint64_t sec, uint32_t nsec) { return (uint32_t)sec * 1000u + nsec / 1000000u; }
#endif
