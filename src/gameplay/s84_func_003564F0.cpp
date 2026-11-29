#include "common.h"
struct O { char pad[0x94]; u8 f; char p1[0xF]; u32 v; };
extern "C" s32 func_00119AD0(void* a);
extern "C" s32 func_0030A6E0(u32* out, void* a, s32 k);
extern "C" s32 func_003564F0(O* o, void* a) {
    s32 k = func_00119AD0(a);
    if (k == 2) {
        u32 x;
        if (func_0030A6E0(&x, a, 2)) {
            o->f = x != 0;
            o->v = 1000;
            return 0;
        }
    }
    if (k == 3) {
        u32 y, z;
        if (func_0030A6E0(&y, a, 2) && func_0030A6E0(&z, a, 3)) {
            u32 w = z;
            o->f = y != 0;
            o->v = w;
            return 0;
        }
    }
    return -1;
}
