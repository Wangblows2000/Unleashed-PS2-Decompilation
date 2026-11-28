#include "common.h"
extern "C" void func_00288EF0();
extern "C" void func_0067ECC8(void* p, s32 v, s32 n);
extern "C" void func_0028D5F0(void* p);
extern s32 D_0087314C;
struct S25I { char pad0[0x24]; s32 w24; char pad1[0x10]; s32 w38; s32 w3c; f32 f40; s32 w44; s32 w48; s32 w4c; s32 w50; s32 w54; char pad2[0x14]; s32 w6c; f32 f70; };
extern "C" void func_00288FD0(S25I* o) {
    if (!D_0087314C) func_00288EF0();
    func_0067ECC8(o, 0, 0x144);
    func_0028D5F0(o);
    o->w24 = -1;
    o->w44 = -1;
    o->w38 = 0x3F800000;
    o->w3c = 0x3F800000;
    o->f40 = (f32)-100000;
    o->w54 = -1;
    o->w50 = -1;
    o->w4c = -1;
    o->w48 = -1;
    o->w6c = 0xBF800000;
    o->f70 = (f32)-1000000;
}
