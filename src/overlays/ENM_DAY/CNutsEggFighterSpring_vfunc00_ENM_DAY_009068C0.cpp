// CNutsEggFighterSpring_vfunc00_ENM_DAY (PS2ROOT/BIN/ENM_DAY.BIN, 516 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00942930[];
extern "C" u8 D_00942940[];
extern "C" u8 D_00942950[];
extern "C" u8 D_00942960[];
extern "C" u8 D_00942970[];
extern "C" void func_00942980();
extern "C" u8 D_00942998[];
extern "C" u8 D_009429A8[];
extern "C" u8 D_009429C0[];
extern "C" u8 D_009429E0[];
extern "C" u8 D_00942A00[];
extern "C" u8 D_00942A20[];
extern "C" u8 D_00942A40[];
extern "C" u8 D_00942A60[];
extern "C" u8 D_00942A80[];
extern "C" f32 ScriptTable_GetFloat(void*, s32, void*, f32);
extern "C" void CNutsEggFighterSpring_vfunc00_ENM_DAY(u8* p0, s32 p1) {
    f32 r0 = ScriptTable_GetFloat(p0, p1, D_00942930, 0.6f);
    *(f32*)(p0 + 0xC) = r0;
    f32 r1 = ScriptTable_GetFloat(p0, p1, D_00942940, 5.0f);
    *(f32*)(p0 + 0x10) = r1;
    f32 r2 = ScriptTable_GetFloat(p0, p1, D_00942950, 13.0f);
    *(f32*)(p0 + 0x14) = r2;
    f32 r3 = ScriptTable_GetFloat(p0, p1, D_00942960, 0.95f);
    *(f32*)(p0 + 0x18) = r3;
    f32 r4 = ScriptTable_GetFloat(p0, p1, D_00942970, 0.8f);
    *(f32*)(p0 + 0x1C) = r4;
    f32 r5 = ScriptTable_GetFloat(p0, p1, (u8*)func_00942980, 0.6f);
    *(f32*)(p0 + 0x20) = r5;
    f32 r6 = ScriptTable_GetFloat(p0, p1, D_00942998, 3.0f);
    *(u32*)(p0 + 0x28) = ((s32)(182.04443f * r6));
    f32 r7 = ScriptTable_GetFloat(p0, p1, D_009429A8, 3.0f);
    *(f32*)(p0 + 0x24) = r7;
    f32 r8 = ScriptTable_GetFloat(p0, p1, D_009429C0, 20.0f);
    *(f32*)(p0 + 0x2C) = r8;
    f32 r9 = ScriptTable_GetFloat(p0, p1, D_009429E0, 60.0f);
    *(f32*)(p0 + 0x30) = r9;
    f32 r10 = ScriptTable_GetFloat(p0, p1, D_00942A00, 7.5f);
    *(f32*)(p0 + 0x34) = r10;
    f32 r11 = ScriptTable_GetFloat(p0, p1, D_00942A20, 22.5f);
    *(f32*)(p0 + 0x38) = r11;
    f32 r12 = ScriptTable_GetFloat(p0, p1, D_00942A40, 11.0f);
    *(f32*)(p0 + 0x3C) = r12;
    f32 r13 = ScriptTable_GetFloat(p0, p1, D_00942A60, 23.0f);
    *(f32*)(p0 + 0x40) = r13;
    f32 r14 = ScriptTable_GetFloat(p0, p1, D_00942A80, 18.0f);
    *(f32*)(p0 + 0x44) = r14;
}
