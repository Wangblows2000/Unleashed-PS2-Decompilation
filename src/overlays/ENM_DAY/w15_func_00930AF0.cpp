// CNutsEggShackle_vfunc00_ENM_DAY (PS2ROOT/BIN/ENM_DAY.BIN, 184 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00945FB8[];
extern "C" u8 D_00945FC8[];
extern "C" u8 D_00945FD8[];
extern "C" u8 D_00945FE8[];
extern "C" f32 ScriptTable_GetFloat(void*, s32, void*, f32);
extern "C" void CNutsEggShackle_vfunc00_ENM_DAY(u8* p0, s32 p1) {
    f32 r0 = ScriptTable_GetFloat(p0, p1, D_00945FB8, 0.5f);
    *(f32*)(p0 + 0xC) = r0;
    f32 r1 = ScriptTable_GetFloat(p0, p1, D_00945FC8, 1.0f);
    *(f32*)(p0 + 0x10) = r1;
    f32 r2 = ScriptTable_GetFloat(p0, p1, D_00945FD8, 20.0f);
    *(f32*)(p0 + 0x14) = r2;
    f32 r3 = ScriptTable_GetFloat(p0, p1, D_00945FE8, 3.0f);
    *(u32*)(p0 + 0x18) = ((s32)(182.04443f * r3));
}
