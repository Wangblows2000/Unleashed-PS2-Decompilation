#include "common.h"
struct E44 { f32 a[9]; s32 b[3]; f32 c[3]; s32 d[2]; };
struct E10 { f32 a[3]; s32 pad; };
struct R44 { char pad[0x40]; f32 a[9]; s32 b[3]; f32 c[3]; s32 d[2]; };
struct R10 { char pad[0x20]; f32 a[3]; };
struct O {
    char p0[0xC]; f32 f0C; f32 f10; f32 f14; f32 f18; s32 p1C;
    E10 e2[2];
    E44 e[7];
    f32 f21C[6]; s32 u234; s32 u238; s32 u23C; s32 u240; s32 u244;
};
extern "C" f32 ScriptTable_GetFloat(O*, void*, const char*, f32);
extern "C" f32 func_002A37F0(O*, void*, const char*, s32, const char*, f32);
extern "C" f32 ScriptTable_GetNestedFloat(O*, void*, const char*, s32, const char*, const char*, f32);
extern "C" s32 func_002A4870(O*, void*, const char*, s32, const char*, const char*, s32);
extern "C" s32 func_002A46F0(O*, void*, const char*, s32, const char*, s32);
extern "C" const char D_0099EEB0[];
extern "C" const char D_0099EEC0[];
extern "C" const char D_0099EED0[];
extern "C" const char D_0099EED8[];
extern "C" const char D_0099EEE0[];
extern "C" const char D_0099EEE8[];
extern "C" const char D_0099EEF8[];
extern "C" const char D_0099EF08[];
extern "C" const char D_0099EF18[];
extern "C" const char D_0099EF28[];
extern "C" const char D_0099EF38[];
extern "C" const char D_0099EF48[];
extern "C" const char D_0099EF58[];
extern "C" const char D_0099EF60[];
extern "C" const char D_0099EF70[];
extern "C" const char D_0099EF80[];
extern "C" const char D_0099EF90[];
extern "C" const char D_0099EFA0[];
extern "C" const char D_0099EFB0[];
extern "C" const char D_0099EFB8[];
extern "C" const char D_0099EFC0[];
extern "C" const char D_0099EFD0[];
extern "C" const char D_0099EFE0[];
extern "C" const char D_0099EFF8[];
extern "C" const char D_0099F010[];
extern "C" const char D_0099F028[];
extern "C" const char D_0099F030[];
extern "C" void CNutsDarkGaiaThonicParam_vfunc00_KEEPER(O* s, void* p) {
    s->f0C = ScriptTable_GetFloat(s, p, D_0099EEB0, 0.0f);
    s->f10 = func_002A37F0(s, p, D_0099EEC0, 0, D_0099EED0, 0.0f);
    s->f14 = func_002A37F0(s, p, D_0099EEC0, 0, D_0099EED8, 0.0f);
    s->f18 = func_002A37F0(s, p, D_0099EEC0, 0, D_0099EEE0, 0.0f);
    for (u32 i = 0; i < 7; i++) {
        R44* e = (R44*)((char*)s + i * sizeof(E44));
        e->a[0] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EEF8, D_0099EF08, 0.0f);
        e->a[1] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EEF8, D_0099EF18, 0.0f);
        e->a[2] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EEF8, D_0099EF28, 0.0f);
        e->a[3] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EF38, D_0099EF08, 0.0f);
        e->a[4] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EF38, D_0099EF18, 0.0f);
        e->a[5] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EF38, D_0099EF28, 0.0f);
        e->a[6] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EF48, D_0099EF08, 0.0f);
        e->a[7] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EF48, D_0099EF18, 0.0f);
        e->a[8] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EF48, D_0099EF28, 0.0f);
        e->b[0] = func_002A4870(s, p, D_0099EEE8, i, D_0099EF58, D_0099EF08, 0);
        e->b[1] = func_002A4870(s, p, D_0099EEE8, i, D_0099EF58, D_0099EF18, 0);
        e->b[2] = func_002A4870(s, p, D_0099EEE8, i, D_0099EF58, D_0099EF28, 0);
        e->c[0] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EF60, D_0099EF08, 0.1f);
        e->c[1] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EF60, D_0099EF18, 0.1f);
        e->c[2] = ScriptTable_GetNestedFloat(s, p, D_0099EEE8, i, D_0099EF60, D_0099EF28, 0.1f);
        e->d[0] = func_002A46F0(s, p, D_0099EEE8, i, D_0099EF70, 0);
        e->d[1] = func_002A46F0(s, p, D_0099EEE8, i, D_0099EF80, 0);
    }
    for (u32 j = 0; j < 2; j++) {
        R10* e = (R10*)((char*)s + j * sizeof(E10));
        e->a[0] = func_002A37F0(s, p, D_0099EF90, j, D_0099EED0, 0.0f);
        e->a[1] = func_002A37F0(s, p, D_0099EF90, j, D_0099EED8, 0.0f);
        e->a[2] = func_002A37F0(s, p, D_0099EF90, j, D_0099EEE0, 0.0f);
    }
    s->u234 = func_002A46F0(s, p, D_0099EFA0, 0, D_0099EFB0, 0);
    s->u238 = func_002A46F0(s, p, D_0099EFA0, 0, D_0099EFB8, 0);
    s->u23C = func_002A46F0(s, p, D_0099EFA0, 0, D_0099EFC0, 0);
    s->f21C[0] = ScriptTable_GetNestedFloat(s, p, D_0099EFD0, 0, D_0099EFE0, D_0099EF08, 0.0f);
    s->f21C[1] = ScriptTable_GetNestedFloat(s, p, D_0099EFD0, 0, D_0099EFE0, D_0099EF18, 0.0f);
    s->f21C[2] = ScriptTable_GetNestedFloat(s, p, D_0099EFD0, 0, D_0099EFE0, D_0099EF28, 0.0f);
    s->f21C[3] = ScriptTable_GetNestedFloat(s, p, D_0099EFD0, 0, D_0099EFF8, D_0099EF08, 0.0f);
    s->f21C[4] = ScriptTable_GetNestedFloat(s, p, D_0099EFD0, 0, D_0099EFF8, D_0099EF18, 0.0f);
    s->f21C[5] = ScriptTable_GetNestedFloat(s, p, D_0099EFD0, 0, D_0099EFF8, D_0099EF28, 0.0f);
    s->u240 = func_002A46F0(s, p, D_0099F010, 0, D_0099F028, 0);
    s->u244 = func_002A46F0(s, p, D_0099F010, 0, D_0099F030, 0);
}
