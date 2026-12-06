#include "common.h"
extern "C" u8 D_0097B920[];
extern "C" u8 D_0097B930[];
extern "C" u8 D_0097B940[];
extern "C" u8 D_0097B950[];
extern "C" u8 D_0097B970[];
extern "C" u8 D_0097B990[];
extern "C" u8 D_0097B9A0[];
extern "C" u8 D_0097B9B0[];
extern "C" u8 D_0097B9C0[];
extern "C" u8 D_0097B9E0[];
extern "C" u8 D_0097B9F0[];
extern "C" u8 D_0097BA00[];
extern "C" u8 D_0097BA20[];
extern "C" u8 D_0097BA40[];
extern "C" u8 D_0097BA60[];
extern "C" u8 D_0097BA80[];
extern "C" u8 D_0097BAA0[];
extern "C" f32 func_002A3640(void*, s32, void*, f32);
extern "C" void CNutsSpookyMaster_vfunc00_ENM_NIGH(u8* p, s32 a) {
    *(f32*)(p + 0xC) = func_002A3640(p, a, D_0097B920, 3.0f);
    *(f32*)(p + 0x10) = func_002A3640(p, a, D_0097B930, 1.5f);
    *(f32*)(p + 0x14) = (f32)(s32)(182.04443f * func_002A3640(p, a, D_0097B940, 5.0f));
    *(f32*)(p + 0x18) = func_002A3640(p, a, D_0097B950, 6.0f);
    *(f32*)(p + 0x1C) = func_002A3640(p, a, D_0097B970, 4.0f);
    *(f32*)(p + 0x20) = -func_002A3640(p, a, D_0097B990, 7.0f);
    if (*(f32*)(p + 0x20) > 0.0f) *(f32*)(p + 0x20) *= -1.0f;
    *(f32*)(p + 0x24) = func_002A3640(p, a, D_0097B9A0, 1.0f);
    *(f32*)(p + 0x28) = func_002A3640(p, a, D_0097B9B0, 4.0f);
    *(f32*)(p + 0x2C) = func_002A3640(p, a, D_0097B9C0, 1.0f);
    *(f32*)(p + 0x30) = func_002A3640(p, a, D_0097B9E0, 3.0f);
    *(f32*)(p + 0x34) = func_002A3640(p, a, D_0097B9F0, 5.0f);
    *(f32*)(p + 0x38) = func_002A3640(p, a, D_0097BA00, 100.0f);
    *(f32*)(p + 0x3C) = func_002A3640(p, a, D_0097BA20, 100.0f);
    *(f32*)(p + 0x40) = func_002A3640(p, a, D_0097BA40, 100.0f);
    *(f32*)(p + 0x44) = func_002A3640(p, a, D_0097BA60, 0.0f);
    *(f32*)(p + 0x48) = func_002A3640(p, a, D_0097BA80, 0.0f);
    *(f32*)(p + 0x4C) = func_002A3640(p, a, D_0097BAA0, 0.0f);
}
