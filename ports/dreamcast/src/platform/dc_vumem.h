/* PS2 VU memories as the EE sees them (0x11000000-0x1100FFFF), owned by dc_vu1.c.
 *   0x11000000-0x11000FFF  VU0 micro memory   4 KiB   (storage only: programs run from the translated chunks)
 *   0x11004000-0x11004FFF  VU0 data memory    4 KiB   dc_vu0_data, the memory the VU0 microcode reads/writes
 *   0x11008000-0x1100BFFF  VU1 micro memory  16 KiB   (storage only)
 *   0x1100C000-0x1100FFFF  VU1 data memory   16 KiB   dc_vu1.mem, the memory the VU1 microcode reads/writes
 *   0x11001000-0x11003FFF, 0x11005000-0x11007FFF: no memory (NULL).
 * dc_ps2hw.c (dc_hw_r32/dc_hw_w32) resolves EE loads/stores through dc_vu_ee_ptr, so an EE store is what the next
 * VU program reads and VU results are what the EE reads back (one copy of each memory). */
#ifndef DC_VUMEM_H
#define DC_VUMEM_H
#include <stdint.h>
#include "dc_vu1.h"

extern dc_vq_t dc_vu0_data[256];
/* Host pointer for the 32-bit word at EE address ea (0x11000000 <= ea < 0x11010000, 4-aligned), NULL in the holes. */
uint32_t *dc_vu_ee_ptr(uint32_t ea);
#endif
