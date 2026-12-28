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
#define GP_CALL_SAME 8u    /* with 1, test builds: the mask is 0 already */
#define GP_CALL_NEXTM 4u   /* the same, but its matrix (0x1FC) and light matrix (0x3F8) may be new too */
/* Constants for VU1, the tag's data: code << 24 | qwords << 16 | VU address = STCYCL 4/4 and UNPACK V4-32, without a packet's first quadword to write, fetch and decode.
 * Bit 15 (test builds): GP_SAME */
#define GP_CONST_CODE 0x0Cu
#define GP_CONST_SAME 0x8000u
/* the same place of a cnt tag: a model's texture list, | n: its data are the addresses of n upload packets, what n call tags without data say (func_00528A10) */
#define GP_TEX_CODE 0x0Du
/* the same place of a cnt tag: registers that change together, mostly a material's, | the places they are kept at (GP_REG_AT, 22 bits); its data: their values, 64 bits each,
 * in the order of the places.  gs_pvr.c gs_pvr_regset sets them in one go */
#define GP_REGS_CODE 0x0Eu
/* the same place of a cnt tag: | n: n meshes, each like the one before it but for registers of its texture (GP_CALL_NEXT).  Its data: an entry for each, one behind the other:
 * the places of the registers it changes (GP_REG_AT; bit 31: test builds, two words more: gs_pvr_kept's), its packet (dc_nnmesh.h), the values, 64 bits each; then up to 8 bytes */
#define GP_MESHES_CODE 0x0Fu
static inline __attribute__((always_inline)) const uint32_t *gp_mesh_next(const uint32_t *e) {
    uint32_t p = e[0];
    for (e += 2; p; p &= p - 1) e += 2;
    return e;
}
const uint32_t *gs_pvr_mesh_regs(const uint32_t *e);   /* gs_pvr.c: an entry's registers; behind it */
/* GS registers a chain keeps the last value of (dc_gspacket.c gp_gs) and test builds compare (gs_pvr.c gs_pvr_kept) */
#define GP_REGS 21
#define GP_REG_AT { [0x06] = 1, [0x08] = 2, [0x14] = 3, [0x3B] = 4, [0x42] = 5, [0x47] = 6, [0x4E] = 7, [0x3D] = 8, [0x1A] = 9, [0x48] = 10, [0x4F] = 11, \
    [0x07] = 12, [0x09] = 13, [0x15] = 14, [0x43] = 15, [0x18] = 16, [0x19] = 17, [0x40] = 18, [0x41] = 19, [0x4C] = 20, [0x4D] = 21 }
#define GP_SUM(x, lo, hi) (((x) << 5 | (x) >> 27) + ((lo) ^ (hi) * 0x9E3779B1u))
/* The registers of a material straight from its set-up (dc_nnmat.c, dc_nntex.c): compared in place with the last value given; no packet to write, to copy and to take apart.
 * dc_gp_begin first, and again after a call of the game's (it may add tags of its own); dc_gp_put (GP_K_x, register, value).  A new value waits for the next tag that draws
 * (dc_gp_flush); dc_gp_late: the values that wait. */
extern uint32_t dc_gp_late;
void dc_gp_flush_now(void);
typedef struct { uint32_t ok, v[GP_REGS + 1][2]; uint8_t at[0x50]; } dc_gp_gs_t;   /* at: 1 + place of a register that is kept; the last place: PRMODE, never kept */
extern dc_gp_gs_t dc_gp_gs;
enum { GP_K_TEX0, GP_K_CLAMP, GP_K_TEX1, GP_K_TEXA, GP_K_ALPHA, GP_K_TEST, GP_K_ZBUF, GP_K_TEST2 = 9, GP_K_ZBUF2 };   /* GP_REG_AT - 1 */
void dc_gp_begin(void), dc_gp_new(uint32_t what, uint32_t lo, uint32_t hi);              /* what: place << 8 | register */
static inline __attribute__((always_inline)) void dc_gp_put(uint32_t k, uint32_t reg, uint32_t lo, uint32_t hi) {
    if (!(dc_gp_gs.ok >> k & 1) || ((dc_gp_gs.v[k][0] ^ lo) | (dc_gp_gs.v[k][1] ^ hi))) dc_gp_new(k << 8 | reg, lo, hi);
}
void dc_gp_state(uint32_t x, uint32_t y);     /* PRMODE's constant (0x1F8), where VU1 has another one */
void dc_gp_lit(uint32_t layer, uint32_t m);   /* a material's colours lit: its first row moved to the second, the first 0 */
/* a material's reference in test builds, low half of its FLUSH: 15: same words as sent last, 14: marked, 0-13 the sum */
static inline uint32_t gp_ref_sum(const uint32_t *w, uint32_t n) {
    uint32_t h = 0;
    for (n *= 4; n; n--) { h = (h ^ *w++) * 0x01000193u; h ^= h >> 15; }
    return (h & 0x3FFF) | 0x4000;
}
#endif
