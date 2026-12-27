/* no occlusion (src/platform/dc_occl.c has its own test, test_occl.sh): for the host tests of the files that call it */
#include "dc_occl.h"
uint32_t dc_occl_live;
uint16_t dc_occl_buf[OC_H][OC_W];
struct dc_occl_cam dc_occl_cam;
void dc_occl_bind(uint32_t obj) { (void)obj; }
void dc_occl_purge(uint32_t from, uint32_t size) { (void)from; (void)size; }
void dc_occl_chip(uint32_t chip, uint32_t opaque) { (void)chip; (void)opaque; }
void dc_occl_hid(uint32_t qwc) { (void)qwc; }
int dc_occl_box(float x, float y, float z, float e[3][3]) { (void)x; (void)y; (void)z; (void)e; return 0; }
