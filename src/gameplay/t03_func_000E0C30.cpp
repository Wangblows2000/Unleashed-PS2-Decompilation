#include "common.h"
extern "C" const int D_00815CA0[];
struct O { char pad[0x40]; int f40, f44, f48, f4C, f50, f54, f58, f5C; };
extern "C" O* func_000E0C30(O* p) {
    p->f50 = 0;
    p->f54 = 0;
    p->f58 = 0;
    p->f5C = D_00815CA0[0];
    p->f40 = 0;
    p->f44 = 0;
    p->f48 = 0;
    p->f4C = 0;
    return p;
}
