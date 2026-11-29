#include "common.h"
struct O { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C; char pad[0x1090 - 0x30]; s32 f1090; };
extern f32 D_008709B4;
extern "C" void func_003F90D0(O*, s32, s32, s32);
extern "C" void func_003F94D0(O*, s32);
extern "C" void func_003F8F70(O* o, f32 f, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    if (o->f2C) {
        o->f18 = 1;
        o->f1C = 0;
        o->f20 = a5;
        o->f8 = (s32)(f / D_008709B4);
        if (o->f8 >= 0x40) o->f8 = 0x3F;
        o->f0 = 0;
        o->f4 = 0;
        o->f10 = 0xFF;
        o->f1090 = 0;
        func_003F90D0(o, a1, a2, a4);
        func_003F94D0(o, a3);
        o->f4 = o->f4 + 1;
    }
}
