#include "common.h"
struct E { s32 h; f32 f4; u8 p8[8]; f32 f10, f14, f18; u8 p1C[4]; f32 f20, f24, f28; u8 p2C[4]; f32 f30, f34, f38; u8 p3C[4]; f32 f40; u8 p44[0xC]; };
struct S { u8 p[0x3A0]; E e[1][32]; };
extern "C" const s32 D_0099F940[];
extern "C" char D_0099F960[];
extern "C" char D_0099F968[];
extern "C" char D_0099F970[];
extern "C" char D_0099F978[];
extern "C" char D_0099F980[];
extern "C" char D_0099F988[];
extern "C" char D_0099F4F0[];
extern "C" char D_0099F4F8[];
extern "C" char D_0099F500[];
extern "C" s32 func_002A46F0(S*, void*, s32, u32, const char*, s32);
extern "C" f32 func_002A37F0(S*, void*, s32, u32, const char*, f32);
extern "C" f32 ScriptTable_GetNestedFloat(S*, void*, s32, u32, const char*, const char*, f32);
extern "C" void func_00999330(S* s, s32 k, void* p) {
    u32 i = 0;
    const s32* pk = &D_0099F940[k];
    s32 v = *pk;
    do {
        s32& h = s->e[k][i].h;
        h = func_002A46F0(s, p, v, i, D_0099F960, 0);
        if (h == -1) return;
        s->e[k][i].f4 = func_002A37F0(s, p, *pk, i, D_0099F968, 0.0f);
        s->e[k][i].f10 = ScriptTable_GetNestedFloat(s, p, *pk, i, D_0099F970, D_0099F4F0, 0.0f);
        s->e[k][i].f14 = ScriptTable_GetNestedFloat(s, p, *pk, i, D_0099F970, D_0099F4F8, 0.0f);
        s->e[k][i].f18 = ScriptTable_GetNestedFloat(s, p, *pk, i, D_0099F970, D_0099F500, 0.0f);
        s->e[k][i].f20 = 0.017453292f * ScriptTable_GetNestedFloat(s, p, *pk, i, D_0099F978, D_0099F4F0, 0.0f);
        s->e[k][i].f24 = 0.017453292f * ScriptTable_GetNestedFloat(s, p, *pk, i, D_0099F978, D_0099F4F8, 0.0f);
        s->e[k][i].f28 = 0.017453292f * ScriptTable_GetNestedFloat(s, p, *pk, i, D_0099F978, D_0099F500, 0.0f);
        s->e[k][i].f30 = ScriptTable_GetNestedFloat(s, p, *pk, i, D_0099F980, D_0099F4F0, 0.0f);
        s->e[k][i].f34 = ScriptTable_GetNestedFloat(s, p, *pk, i, D_0099F980, D_0099F4F8, 0.0f);
        s->e[k][i].f38 = ScriptTable_GetNestedFloat(s, p, *pk, i, D_0099F980, D_0099F500, 0.0f);
        s->e[k][i].f40 = func_002A37F0(s, p, *pk, i, D_0099F988, 0.0f);
    } while (++i < 32);
}
