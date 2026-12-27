/* dc_gspacket.c "constants VU1 has already" */
#ifndef DC_GSPACKET_H
#define DC_GSPACKET_H
#include <stdint.h>
/* The channel's tag pointer behind the last tag known to leave VU1's constants alone; 0: none.  Weak in every file that has it: tests link them alone */
extern uint32_t dc_gp_at;
#define GP_SAME 0x00005A4Du               /* NOP: these constants are in VU1 memory (test builds: dc_vu1.c dc_vu1_packet looks) */
/* a material's reference in test builds, low half of its FLUSH: 15: same words as sent last, 14: marked, 0-13 the sum */
static inline uint32_t gp_ref_sum(const uint32_t *w, uint32_t n) {
    uint32_t h = 0;
    for (n *= 4; n; n--) { h = (h ^ *w++) * 0x01000193u; h ^= h >> 15; }
    return (h & 0x3FFF) | 0x4000;
}
#endif
