/* Course meshes that no camera place in the cell the camera is in can see, worked out at build time (dc_hidden.c, assets/tools/sno/hidden.py). */
#ifndef DC_HIDDEN_H
#define DC_HIDDEN_H
#include <stdint.h>

/* a bit a vertex list of the model being drawn: its mesh sets are left out (dc_meshcull.c); 0 outside a course part's draw */
extern uint32_t dc_hid_cur[2];
/* chip: a CStageChip about to be drawn.  Sets dc_hid_cur; 1: nothing of it can be seen */
int dc_hid_part(uint32_t chip);
/* ring: a GimRing in view, before anything of it is set up.  1: behind the course */
int dc_hid_ring(uint32_t ring);
static inline void dc_hid_end(void) { dc_hid_cur[0] = dc_hid_cur[1] = 0; }
static inline int dc_hid_set(uint32_t vlist) { return vlist < 64u && (dc_hid_cur[vlist >> 5] >> (vlist & 31u) & 1u); }
void dc_hid_report(void);
#endif
