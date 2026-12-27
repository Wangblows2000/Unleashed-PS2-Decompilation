/* Products of matrices that only go to the picture or to a visibility test (dc_mat4.c): with FTRV, whose last bits differ from the original's
 * sums; what the game computes with stays with func_005184C0.
 *   dc_mat4_x (d, a, b): d = func_005184C0's product; d == a, d == b or apart from both.  ~55 cycles, func_005184C0 ~150.
 *   dc_node_x (d, a, l, p, m): d = a l and, unless p is 0, p = d m.  l: 16 floats at a multiple of 8.
 * Addresses are rounded down to 16 bytes (l: not).  Uses XMTRX, as every VU1 handler does: nothing keeps a matrix there from one packet to the next. */
#ifndef DC_MAT4_H
#define DC_MAT4_H
#include <stdint.h>
uint32_t func_005184C0(uint32_t d, uint32_t a, uint32_t b);
#ifdef __sh__
void dc_mat4_x(uint32_t d, uint32_t a, uint32_t b);
void dc_node_x(uint32_t d, uint32_t a, const float *l, uint32_t p, uint32_t m);
#else
static inline void dc_mat4_x(uint32_t d, uint32_t a, uint32_t b) { func_005184C0(d, a, b); }
#endif
#endif
