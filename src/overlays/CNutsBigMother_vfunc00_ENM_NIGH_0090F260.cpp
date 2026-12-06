/* t26: ENM_NIGH 0x0090F260, 412 bytes. Read the tuning parameters from the parameter block into +0xC..+0x30 (one angle converted to 16-bit units, one value forced non-positive); names UNKNOWN. */
#include "common.h"
extern "C" u8 D_00978E48[];
extern "C" u8 D_00978E58[];
extern "C" u8 D_00978E68[];
extern "C" u8 D_00978E80[];
extern "C" u8 D_00978E90[];
extern "C" u8 D_00978EA0[];
extern "C" u8 D_00978EA8[];
extern "C" u8 D_00978EC0[];
extern "C" u8 D_00978EE0[];
extern "C" u8 D_00978F00[];
extern "C" f32 ScriptTable_GetFloat(void* p, s32 b, void* name, f32 def);
extern "C" void CNutsBigMother_vfunc00_ENM_NIGH(u8* self, s32 blk) {
    *(f32*)(self + 0xC) = ScriptTable_GetFloat(self, blk, D_00978E48, 3.0f);
    *(f32*)(self + 0x10) = ScriptTable_GetFloat(self, blk, D_00978E58, 3.0f);
    *(f32*)(self + 0x14) = (f32)(s32)(182.04443f * ScriptTable_GetFloat(self, blk, D_00978E68, 3.75f));
    *(f32*)(self + 0x18) = -ScriptTable_GetFloat(self, blk, D_00978E80, 7.0f);
    if (*(f32*)(self + 0x18) > 0.0f) *(f32*)(self + 0x18) *= -1.0f;
    *(f32*)(self + 0x1C) = ScriptTable_GetFloat(self, blk, D_00978E90, 1.0f);
    *(f32*)(self + 0x20) = ScriptTable_GetFloat(self, blk, D_00978EA0, 1.0f);
    *(f32*)(self + 0x24) = ScriptTable_GetFloat(self, blk, D_00978EA8, 4.0f);
    *(f32*)(self + 0x28) = ScriptTable_GetFloat(self, blk, D_00978EC0, 1.0f);
    *(f32*)(self + 0x2C) = ScriptTable_GetFloat(self, blk, D_00978EE0, 6.0f);
    *(f32*)(self + 0x30) = ScriptTable_GetFloat(self, blk, D_00978F00, 5.0f);
}
