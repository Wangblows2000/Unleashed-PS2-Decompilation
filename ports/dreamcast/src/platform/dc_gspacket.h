/* dc_gspacket.c "constants VU1 has already" */
#ifndef DC_GSPACKET_H
#define DC_GSPACKET_H
#include <stdint.h>
/* The channel's tag pointer behind the last tag known to leave VU1's constants alone; 0: none.  Weak in every file that has it: tests link them alone */
extern uint32_t dc_gp_at;
#define GP_SAME 0x00005A4Du               /* NOP: these constants are in VU1 memory (test builds: dc_vu1.c dc_vu1_packet looks) */
/* Second VIFcode of a ref tag (does not exist on the PS2): what the game's one-quadword packets do, without the packet; then the tag's data, if it has any.
 * | 0: BASE 0, OFFSET 0x200, MSCAL 0 (0x537EA0); | 1: STMASK 0 (0x523B80) */
#define GP_CALL_CODE 0x0Bu
/* with 0, a mesh's tag: since the mesh before it in the chain nothing but registers of its texture has changed (same program, constants, state, target) */
#define GP_CALL_NEXT 2u
#define GP_CALL_NEXTM 4u   /* the same, but its matrix (0x1FC) and light matrix (0x3F8) may be new too */
/* GS registers a chain keeps the last value of (dc_gspacket.c gp_gs) and test builds compare (gs_pvr.c gs_pvr_kept) */
#define GP_REGS 21
#define GP_REG_AT { [0x06] = 1, [0x08] = 2, [0x14] = 3, [0x3B] = 4, [0x42] = 5, [0x47] = 6, [0x4E] = 7, [0x3D] = 8, [0x1A] = 9, [0x48] = 10, [0x4F] = 11, \
    [0x07] = 12, [0x09] = 13, [0x15] = 14, [0x43] = 15, [0x18] = 16, [0x19] = 17, [0x40] = 18, [0x41] = 19, [0x4C] = 20, [0x4D] = 21 }
#define GP_SUM(x, lo, hi) (((x) << 5 | (x) >> 27) + ((lo) ^ (hi) * 0x9E3779B1u))
/* a material's reference in test builds, low half of its FLUSH: 15: same words as sent last, 14: marked, 0-13 the sum */
static inline uint32_t gp_ref_sum(const uint32_t *w, uint32_t n) {
    uint32_t h = 0;
    for (n *= 4; n; n--) { h = (h ^ *w++) * 0x01000193u; h ^= h >> 15; }
    return (h & 0x3FFF) | 0x4000;
}
#endif
