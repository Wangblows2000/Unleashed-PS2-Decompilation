/* dc_quad.c: one quad's packet (dc_particle.c) without the VU1 kernels */
#ifndef DC_QUAD_H
#define DC_QUAD_H
#include "dc_vu1.h"
int dc_quad_draw(dc_vu1_t *v, const uint32_t *in);
/* the quads of one effect node in one DMA tag (dc_particle.c -> dc_vu1.c quads_packet): {DC_QUADS, n, 0, 0}, the model's corners x y z (4 x 3), its u (4), v (4), then n times
 * {matrix (16), colour r | g << 8 | b << 16 | a << 24, u v offset, 0} */
#define DC_QUADS 0x00005155u             /* VIF code 0 (NOP) with a non-zero immediate: in no PS2 packet */
enum { DC_QUADS_HEAD = 24, DC_QUADS_EACH = 20 };                  /* words */
/* the same code, third word DC_RINGS: small rings (dc_gspacket.c dc_gp_rings -> dc_vu1.c rings_packet): {DC_QUADS, n, DC_RINGS, the ring's mesh packet}, then n times its place against
 * the ring drawn last, in the model's own axes {x, y, z, 0} */
enum { DC_RINGS = 1, DC_RINGS_MAX = 32 };
/* writing one (dc_particle.c, dc_orb.c); model+0x18 -> the corners, 0x18 bytes each, model+0x1C -> u (4), v (4) */
typedef struct { uint32_t head, at, n; } pt_many_t;
uint32_t pt_many_slot(pt_many_t *q, uint32_t model);
void pt_many_put(pt_many_t *q);
void pt_many_close(pt_many_t *q);
uint32_t dc_quads_draw(dc_vu1_t *v, const uint32_t *w, uint32_t i);
void dc_quads_one(const uint32_t *w, uint32_t i, uint32_t *o);    /* quad i as a packet of 88 words */
typedef struct { uint32_t drawn, out, undrawn, near, state, other, cut; } dc_quad_stats_t;   /* cut: cut here (drawn, or refused after it); near, state, other: refused (the kernels drew it) */
extern dc_quad_stats_t dc_quad_stats;
void dc_quad_report(void) __attribute__((weak));   /* "quads:", after the strips' lines (dc_strip_report) */
#endif
