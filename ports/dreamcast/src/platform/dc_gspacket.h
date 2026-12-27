/* dc_gspacket.c "constants VU1 has already" */
#ifndef DC_GSPACKET_H
#define DC_GSPACKET_H
#include <stdint.h>
/* The channel's tag pointer behind the last tag known to leave VU1's constants alone; 0: none.  Weak in every file that has it: tests link them alone */
extern uint32_t dc_gp_at;
#define GP_SAME 0x00005A4Du               /* NOP: these constants are in VU1 memory (test builds: dc_vu1.c dc_vu1_packet looks) */
#endif
