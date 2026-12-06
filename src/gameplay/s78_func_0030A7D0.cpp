#include "common.h"
extern "C" s32 func_001F54F0(void*, void*);
extern "C" s32 SquirrelObject_GetBoolByName(void*, void*);
extern "C" s32 func_001F5580(void*, void*);
extern "C" f32 SquirrelObject_GetFloatByName(void*, void*);
extern "C" char D_007D2888[], D_007D2898[], D_007D28A8[], D_007D28B0[], D_007D28B8[], D_007D28C0[], D_007D28C8[];
struct S { u8 b0; char p0[3]; s32 w4; f32 f8; s32 wC; u8 b10; u8 b11; char p1[2]; s32 w14; };
extern "C" void func_0030A7D0(S* o, void* r) {
    s32 a = func_001F54F0(r, D_007D2888);
    u8 b = SquirrelObject_GetBoolByName(r, D_007D2898);
    u8 c = SquirrelObject_GetBoolByName(r, D_007D28A8);
    s32 d = func_001F5580(r, D_007D28B0);
    f32 e = SquirrelObject_GetFloatByName(r, D_007D28B8);
    s32 f = func_001F54F0(r, D_007D28C0);
    o->b0 = SquirrelObject_GetBoolByName(r, D_007D28C8);
    o->w4 = f;
    o->f8 = e;
    o->wC = d;
    o->b10 = c;
    o->b11 = b;
    o->w14 = a;
}
