/* Occlusion of the course's meshes by a few big faces of the course itself (dc_occl.c; docs/VU1.md "Occlusion").
 *
 * dc_occl_buf: OC_W x OC_H cells over the view rectangle.  A cell holds OC_Z / w of the farthest point a face has in it, and only when that face covers the whole
 * cell; the nearest of all faces stays.  A box is hidden when every cell its outline touches holds a depth nearer than its nearest corner.  So nothing depends on
 * two faces meeting, and a face hides neither its own mesh nor one in its plane: their nearest corner is never behind the farthest point of a cell they touch. */
#ifndef DC_OCCL_H
#define DC_OCCL_H
#include <stdint.h>

#define OC_W 64
#define OC_H 48
#define OC_Z 32000.0f
#define OC_NEAR 1.0f          /* nearer than this nothing covers and nothing is hidden */
#define OC_E (1.0f / 32.0f)   /* of a cell: rounding */
#define OC_BACK 0.1f          /* units the plane of a face counts as farther away than it is, and a box as nearer: rounding, corners in 1/32 unit */
#define OC_CORNERS 32
#define OC_LOOPS 4

/* a face in a model file (assets/tools/sno/faces.py): a patch of joined triangles that all look much the same way.  area in 8 square units; corners of all its
 * outlines; 1: seen from both sides; mean normal x 32767; the patch lies between lo and hi along that normal; the corners of each outline, the patch on their left
 * seen from the front (so holes run the other way); the rectangle about it: middle, long axis x 127, half sides along and across; then the corners x y z.  All
 * lengths in 1/32 unit about the centre of the object's sphere.  They follow the packet of a rigid vertex list, whose word + 0x0C says how many there are.
 * A point of the picture is behind the patch when the outlines go round it once: that holds for any patch, flat or not, seen from anywhere */
typedef struct { uint16_t area; uint8_t n, two; int16_t nrm[3], lo, hi; uint8_t len[OC_LOOPS]; int16_t mid[3]; int8_t axis[3], pad; uint16_t ha, hb; int16_t c[]; } oc_face_t;
#define OC_FSIZE(n) (32u + 6u * (uint32_t)(n))

struct dc_occl_cam { float kx, ox, ky, oy; };   /* view space -> cells: X = ox + kx x / w, Y = oy + ky y / w; w = -z */
extern struct dc_occl_cam dc_occl_cam;
extern uint16_t dc_occl_buf[OC_H][OC_W];
extern uint32_t dc_occl_live;          /* not 0: the chip now drawn may be tested, dc_occl_buf is of this picture and this view; the number of its projection */

void dc_occl_bind(uint32_t obj);                       /* dc_nnsphere.c: a model file bound, its pages in memory */
void dc_occl_purge(uint32_t from, uint32_t size);      /* its memory given to another file */
void dc_occl_chip(uint32_t chip, uint32_t opaque);     /* dc_chipdraw.c: a chip is about to draw its model; 0: it is done */
void dc_occl_hid(uint32_t qwc);                        /* dc_meshcull.c: a mesh set is not drawn, its packet's size */
int dc_occl_face(const float *m, const float *s, const oc_face_t *f);      /* a face of an object with sphere s, m: object -> view: the cells it covers */
int dc_occl_box(float x, float y, float z, float e[3][3]);   /* the box about x y z (view space) with half edges e[k] = {x, y, z}: 1 hidden */
uint32_t dc_disp_coming(const uint32_t *own, uint32_t n);    /* dc_gfx_policy.c: which of these chips the running list draws in the solid pass (bits) */
uint32_t dc_mc_proj(float *p);                         /* dc_meshcull.c: the projection's number (0: not usable); p: right and down in pixels at x / w = 1, y / w = 1, the view rectangle x0 x1 y0 y1 about the centre */

/* before the box: the cell of its middle, moved into the picture, is one of those its outline touches (if it touches any), and its nearest corner is no farther
 * than the middle.  0: not hidden */
static inline __attribute__((always_inline)) int dc_occl_may(float x, float y, float z) {
    const float w = -z;
    if (!(w > OC_NEAR)) return 0;
    const float q = 1.0f / w, fx = dc_occl_cam.ox + dc_occl_cam.kx * x * q, fy = dc_occl_cam.oy + dc_occl_cam.ky * y * q;
    const int cx = !(fx > 0.0f) ? 0 : fx >= (float)OC_W ? OC_W - 1 : (int)fx, cy = !(fy > 0.0f) ? 0 : fy >= (float)OC_H ? OC_H - 1 : (int)fy;
    return (float)dc_occl_buf[cy][cx] > OC_Z * q;
}
#endif
