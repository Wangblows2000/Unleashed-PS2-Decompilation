/* dc_quad.c: one quad's packet (dc_particle.c) without the VU1 kernels */
#ifndef DC_QUAD_H
#define DC_QUAD_H
#include "dc_vu1.h"
int dc_quad_draw(dc_vu1_t *v, const uint32_t *in);
typedef struct { uint32_t drawn, out, undrawn, near, state, other, cut; } dc_quad_stats_t;   /* cut: cut here (drawn, or refused after it); near, state, other: refused (the kernels drew it) */
extern dc_quad_stats_t dc_quad_stats;
void dc_quad_report(void) __attribute__((weak));   /* "quads:", after the strips' lines (dc_strip_report) */
#endif
