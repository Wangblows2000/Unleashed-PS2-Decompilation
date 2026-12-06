#include "common.h"
struct Entry { u8 b0; s32 x4; s32 x8; s32 xC; s32 x10; s32 x14; };
extern u8 D_00873318;
extern s32 D_0087331C;
extern s32 D_00873320;
extern Entry D_00885EF0[];
extern "C" s32 sq_getinteger(void* v, s32 i, s32* p);
extern "C" s32 sq_getstring(void* v, s32 i, s32* p);
extern "C" s32 func_00119840(void* v, s32 i, s32* p);
extern "C" s32 func_00308440(void* v) {
    if (D_00873318) return -1;
    Entry e;
    {
        u8* c = (u8*)&e;
        u32 n = sizeof(e);
        if (c) {
            for (; n != 0; n--) *c++ = 0;
        }
    }
    sq_getinteger(v, 2, &e.x4);
    sq_getstring(v, 3, &e.x8);
    sq_getinteger(v, 4, &e.xC);
    sq_getstring(v, 5, &e.x10);
    func_00119840(v, -1, &e.x14);
    D_00885EF0[D_0087331C++] = e;
    if (D_0087331C >= 10) D_0087331C = 0;
    if (D_0087331C == D_00873320) {
        if (++D_00873320 >= 10) D_00873320 = 0;
    }
    return 0;
}
