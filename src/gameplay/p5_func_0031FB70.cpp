#include "common.h"
struct E { u16 idx : 12; u16 a : 1; u16 b : 1; u16 c : 1; u16 d : 1; };
struct T { u8 x : 6; u8 y : 2; u8 pad; u16 z : 11; u16 w : 5; };
extern "C" const E D_007D3F10[];
extern "C" const T D_007D3A10[];
extern "C" s32 func_0031FB70(u32 id, s32* o1, s32* o2, s32* o3, s32* o4, s32* o5) {
    const E* et = D_007D3F10;
    const T* tt = D_007D3A10;
    s32 r;
    if (id < 0x162) {
        const E* e = &et[id];
        u32 i = e->idx;
        r = 1;
        *o3 = e->a;
        *o4 = e->b;
        *o5 = e->c;
        *o1 = tt[i].x;
        *o2 = tt[i].z;
    } else {
        r = 0;
    }
    return r;
}
