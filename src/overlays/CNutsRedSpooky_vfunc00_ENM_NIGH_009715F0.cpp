#include "common.h"
extern "C" u8 D_00982A48[];
extern "C" u8 D_00982A60[];
extern "C" u8 D_00982A80[];
extern "C" u8 D_00982A90[];
extern "C" u8 D_00982AA0[];
extern "C" u8 D_00982AB0[];
extern "C" u8 D_00982AC0[];
extern "C" u8 D_00982AD0[];
extern "C" u8 D_00982AE0[];
extern "C" u8 D_00982AF0[];
extern "C" u8 D_00982B00[];
extern "C" u8 D_00982B10[];
extern "C" u8 D_00982B20[];
extern "C" u8 D_00982B28[];
extern "C" u8 D_00982B40[];
extern "C" f32 ScriptTable_GetFloat(void* p, s32 b, void* name, f32 def);
extern "C" void CNutsRedSpooky_vfunc00_ENM_NIGH(u8* self, s32 blk) {
    *(f32*)(self + 0xC) = ScriptTable_GetFloat(self, blk, D_00982A48, 3.0f);
    *(f32*)(self + 0x10) = ScriptTable_GetFloat(self, blk, D_00982A60, 2.0f);
    *(f32*)(self + 0x14) = ScriptTable_GetFloat(self, blk, D_00982A80, 2.0f);
    *(f32*)(self + 0x18) = ScriptTable_GetFloat(self, blk, D_00982A90, 2.0f);
    *(f32*)(self + 0x1C) = (f32)(s32)(182.04443f * ScriptTable_GetFloat(self, blk, D_00982AA0, 20.0f));
    *(f32*)(self + 0x20) = -ScriptTable_GetFloat(self, blk, D_00982AB0, 7.0f);
    if (*(f32*)(self + 0x20) > 0.0f) *(f32*)(self + 0x20) *= -1.0f;
    *(f32*)(self + 0x24) = ScriptTable_GetFloat(self, blk, D_00982AC0, 2.0f);
    *(f32*)(self + 0x28) = ScriptTable_GetFloat(self, blk, D_00982AD0, 1.0f);
    *(f32*)(self + 0x2C) = ScriptTable_GetFloat(self, blk, D_00982AE0, 15.0f);
    *(f32*)(self + 0x30) = ScriptTable_GetFloat(self, blk, D_00982AF0, 3.0f);
    *(f32*)(self + 0x34) = ScriptTable_GetFloat(self, blk, D_00982B00, 5.0f);
    *(f32*)(self + 0x38) = ScriptTable_GetFloat(self, blk, D_00982B10, 70.0f);
    *(f32*)(self + 0x3C) = ScriptTable_GetFloat(self, blk, D_00982B20, 10.0f);
    *(f32*)(self + 0x40) = ScriptTable_GetFloat(self, blk, D_00982B28, 4.0f);
    *(f32*)(self + 0x44) = ScriptTable_GetFloat(self, blk, D_00982B40, 2.0f);
}
