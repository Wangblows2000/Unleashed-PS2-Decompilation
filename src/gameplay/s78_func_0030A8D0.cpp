#include "common.h"
extern "C" s32 func_001F54F0(void*, void*);
extern "C" s32 SquirrelObject_GetBoolByName(void*, void*);
extern "C" s32 func_001F5580(void*, void*);
extern "C" f32 SquirrelObject_GetFloatByName(void*, void*);
extern "C" char D_007D2888[], D_007D28A8[], D_007D28B0[], D_007D28C8[], D_007D28D0[];
struct S { u8 b0; u8 b1; char p0[2]; f32 f4; s32 w8; s32 wC; };
extern "C" void func_0030A8D0(S* o, void* r) {
    s32 a = func_001F5580(r, D_007D28B0);
    s32 b = func_001F54F0(r, D_007D2888);
    f32 c = SquirrelObject_GetFloatByName(r, D_007D28D0);
    u8 d = SquirrelObject_GetBoolByName(r, D_007D28C8);
    o->b0 = SquirrelObject_GetBoolByName(r, D_007D28A8);
    o->b1 = d;
    o->f4 = c;
    o->w8 = b;
    o->wC = a;
}
