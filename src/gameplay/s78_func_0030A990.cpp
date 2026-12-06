#include "common.h"
extern "C" s32 func_001F54F0(void*, void*);
extern "C" s32 SquirrelObject_GetBoolByName(void*, void*);
extern "C" s32 func_001F5580(void*, void*);
extern "C" f32 SquirrelObject_GetFloatByName(void*, void*);
extern "C" char D_007D2888[], D_007D28A8[], D_007D28B0[], D_007D28C8[], D_007D28D8[], D_007D28E8[], D_007D28F8[];
struct S { u8 b0; u8 b1; char p0[2]; s32 w4; f32 f8; f32 fC; f32 f10; s32 w14; };
extern "C" void func_0030A990(S* o, void* r) {
    s32 a = func_001F54F0(r, D_007D2888);
    f32 z, y, x;
    x = SquirrelObject_GetFloatByName(r, D_007D28D8);
    y = SquirrelObject_GetFloatByName(r, D_007D28E8);
    z = SquirrelObject_GetFloatByName(r, D_007D28F8);
    s32 d = func_001F5580(r, D_007D28B0);
    u8 c = SquirrelObject_GetBoolByName(r, D_007D28A8);
    o->b0 = SquirrelObject_GetBoolByName(r, D_007D28C8);
    o->b1 = c;
    o->w4 = d;
    o->f8 = z;
    o->fC = y;
    o->f10 = x;
    o->w14 = a;
}
