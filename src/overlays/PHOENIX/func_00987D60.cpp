#include "common.h"
struct E { s32 unk0; s32 unk4; u8 unk8; };
extern E D_0099EB10[]; extern E D_0099EC90[];
extern "C" s32 func_002C5D30(s32, s32, s32, s32, f32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" s32 func_00987D60(s32 a0, s32 idx, s32 arg, s32 sel) {
    E* e;
    if (sel == 0) e = &D_0099EB10[idx];
    else if (sel == 1) e = &D_0099EC90[idx];
    else e = 0;
    if (e) {
        if (e->unk8 != 0) return func_002C5D30(e->unk0, arg, 0, 0, 500.0f);
        return func_002C5C30(e->unk4, 0, 0, 0);
    }
    return -1;
}
