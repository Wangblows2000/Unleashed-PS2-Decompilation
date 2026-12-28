/* Batches turned away (docs/VU1.md): of a mesh whose back faces the PVR culls, a batch whose triangles all face away is not drawn.  The mesh packet's last 5 nb bytes (DC_NM1_DIR), one group a
 * batch: a cone that holds the normals of its triangles as they are wound, (p1 - p0) x (p2 - p0) for a strip's even ones: axis n (s8 x 3), |n| its sine k, |n| h / r, h: how far a triangle's plane lies
 * at most behind the sphere's centre c (both rounded up).  All face away if n . (c - eye) >= k |eye - c| + h r: then normal . (eye - corner) <= 0 for each of them. */
#ifndef DC_FACE_H
#define DC_FACE_H
#include <math.h>
#include <stdint.h>
#include "dc_nnmesh.h"
#define DC_FACE_MAX 256u                                          /* batches looked at together */
typedef struct { float x, y, z, e; uint8_t m[DC_FACE_MAX]; } dc_face_t;   /* the eye from the grid's origin in the grid's steps, the slack for its rounding; 1: a batch turned away.  dc_strip_sh4.c dc_face_m: this order */
static inline const int8_t *dc_face_dirs(const dc_nm1_t *const h) { return (const int8_t *)h + 4 * h->nwords - 5 * h->nb; }
/* The eye in the model, E, from the rows R: GS x, y, z, w of a position (x, y: `mid` w added); front: the culling takes triangles with a positive cross product on the screen, else the others.
 * The game's matrices: d > 0 (its y goes up, the GS's down), culled is d x normal . (corner - eye) > 0.  0: a mirrored matrix, its other side is culled: the cones are not for that */
static inline int dc_face_eye(float E[3], const float R[4][4], const int front, const float mid) {
    float A[4], B[4]; const float *const W = R[3];
    for (int i = 0; i < 4; i++) { const float w = mid * W[i]; A[i] = R[0][i] - w; B[i] = R[1][i] - w; }
    const float p0 = B[1] * W[2] - B[2] * W[1], p1 = B[2] * W[0] - B[0] * W[2], p2 = B[0] * W[1] - B[1] * W[0];   /* B x W */
    const float d = (A[0] * p0 + A[1] * p1) + A[2] * p2;
    if (!(front ? d > 0.0f : d < 0.0f)) return 0;
    const float i = -1.0f / d, a = A[3] * i, b = B[3] * i, w = W[3] * i;
    E[0] = (p0 * a + (W[1] * A[2] - W[2] * A[1]) * b) + (A[1] * B[2] - A[2] * B[1]) * w;
    E[1] = (p1 * a + (W[2] * A[0] - W[0] * A[2]) * b) + (A[2] * B[0] - A[0] * B[2]) * w;
    E[2] = (p2 * a + (W[0] * A[1] - W[1] * A[0]) * b) + (A[0] * B[1] - A[1] * B[0]) * w;
    return 1;
}
/* i: 1 / the grid's step */
static inline void dc_face_grid(dc_face_t *const o, const float E[3], const float *const g, const float i) {
    o->x = (E[0] - g[0]) * i; o->y = (E[1] - g[1]) * i; o->z = (E[2] - g[2]) * i;
    o->e = (((fabsf(o->x) + fabsf(o->y)) + fabsf(o->z)) + ((fabsf(g[0]) + fabsf(g[1])) + fabsf(g[2])) * i) * (127.0f * 0x1p-19f);
}
/* f->m of nb batches, 1 to DC_FACE_MAX: n their directions, q their entries' q (0.125: a thousandth of the distance; no number: not away) */
#ifdef __sh__
void dc_face_m(dc_face_t *f, const int8_t *n, const uint16_t *q, uint32_t nb);
#else
#define dc_face_m dc_face_c
#endif
static inline void dc_face_c(dc_face_t *f, const int8_t *n, const uint16_t *q, uint32_t nb) {
    for (uint32_t j = 0; j < nb; j++, n += 5, q += 8) {
        const float x = (float)q[0] - f->x, y = (float)q[1] - f->y, z = (float)q[2] - f->z;
        const float a = (((float)n[0] * x + (float)n[1] * y) + ((float)n[2] * z - (float)n[4] * (float)q[3])) - f->e, k = (float)n[3] + 0.125f;
        f->m[j] = a * fabsf(a) > (k * k) * ((x * x + y * y) + z * z);
    }
}
#endif
