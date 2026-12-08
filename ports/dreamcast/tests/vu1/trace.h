/* -include'd into a VU1C_TRACE=1 translation (vu1diff trace build): prints chunk-local pair index and VI state. */
#include <stdio.h>
#define VU_TR(i_) fprintf(stderr, "C %s %d vi %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x\n", __func__ + 5, (i_), vi[1], vi[2], vi[3], vi[4], vi[5], vi[6], vi[7], vi[8], vi[9], vi[10], vi[11], vi[12], vi[13], vi[14], vi[15])
