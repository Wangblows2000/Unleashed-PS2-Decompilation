/* t10: ENM_NIGH 0x008E3730, 356 bytes. Load seven named tuning parameters (with defaults) into fields +0xC..+0x24; one is converted from degrees to a whole binary angle, two are forced non-positive; roles TENTATIVE. */
#include "common.h"
extern "C" u8 D_00974868[];
extern "C" u8 D_00974878[];
extern "C" u8 D_00974890[];
extern "C" u8 D_009748A0[];
extern "C" u8 D_009748B8[];
extern "C" u8 D_009748C8[];
extern "C" u8 D_009748E0[];
extern "C" f32 ScriptTable_GetFloat(void*, s32, void*, f32);
extern "C" void CNutsDarkFloat_vfunc00_ENM_NIGH(u8* p, s32 a) {
    *(f32*)(p + 0xC) = ScriptTable_GetFloat(p, a, D_00974868, 3.0f);
    *(f32*)(p + 0x10) = (f32)(s32)(182.04443f * ScriptTable_GetFloat(p, a, D_00974878, 5.0f));
    *(f32*)(p + 0x14) = -ScriptTable_GetFloat(p, a, D_00974890, 7.0f);
    if (*(f32*)(p + 0x14) > 0.0f) *(f32*)(p + 0x14) *= -1.0f;
    *(f32*)(p + 0x18) = -ScriptTable_GetFloat(p, a, D_009748A0, 0.5f);
    if (*(f32*)(p + 0x18) > 0.0f) *(f32*)(p + 0x18) *= -1.0f;
    *(f32*)(p + 0x1C) = ScriptTable_GetFloat(p, a, D_009748B8, 1.0f);
    *(f32*)(p + 0x20) = ScriptTable_GetFloat(p, a, D_009748C8, 4.0f);
    *(f32*)(p + 0x24) = ScriptTable_GetFloat(p, a, D_009748E0, 1.0f);
}
