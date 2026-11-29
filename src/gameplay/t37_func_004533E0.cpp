#include "common.h"
struct Obj { char pad[0x174]; s32 idx; };
extern "C" s32 func_004533E0(Obj* self) {
    s32 tab[7] = { 6, 2, 3, 2, 3, 3, 2 };
    s32 i = self->idx;
    if (i < 0) return -1;
    if ((u32)i <= 6) return tab[i];
    return -1;
}
