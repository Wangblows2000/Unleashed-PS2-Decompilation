#include "common.h"
struct E1 { f32 a, b, c, p0, d, e; u8 p1[8]; };
struct E2 { f32 a, b; };
struct O {
    u8 p0[0x20]; f32 u20, u24, u28, p2C, u30; u8 p34[0xC];
    E1 e40[6]; E2 e100[3]; E2 e118[3]; s32 u130, u134, u138, u13C, u140;
};
extern "C" const char D_0099F6C0[];
extern "C" const char D_0099F6D8[];
extern "C" const char D_0099F6E0[];
extern "C" const char D_0099F6E8[];
extern "C" const char D_0099F6F0[];
extern "C" const char D_0099F700[];
extern "C" const char D_0099F720[];
extern "C" const char D_0099F728[];
extern "C" const char D_0099F738[];
extern "C" const char D_0099F740[];
extern "C" const char D_0099F748[];
extern "C" const char D_0099F760[];
extern "C" const char D_0099F778[];
extern "C" const char D_0099F780[];
extern "C" const char D_0099F788[];
extern "C" const char D_0099F798[];
extern "C" const char D_0099F7A0[];
extern "C" const char D_0099F7A8[];
extern "C" f32 func_002A37F0(O*, void*, const char*, s32, const char*, f32);
extern "C" s32 func_002A46F0(O*, void*, const char*, s32, const char*, s32);
extern "C" void CNutsPhoenixParam_vfunc00_PHOENIX(O* s, void* p) {
    s->u20 = func_002A37F0(s, p, D_0099F6C0, 0, D_0099F6D8, 0.0f);
    s->u24 = func_002A37F0(s, p, D_0099F6C0, 0, D_0099F6E0, 0.0f);
    s->u28 = func_002A37F0(s, p, D_0099F6C0, 0, D_0099F6E8, 0.0f);
    s->u30 = func_002A37F0(s, p, D_0099F6C0, 0, D_0099F6F0, 0.0f);
    for (u32 i = 0; i < 6; i++) {
        s->e40[i].a = func_002A37F0(s, p, D_0099F700, i, D_0099F6D8, 0.0f);
        s->e40[i].b = func_002A37F0(s, p, D_0099F700, i, D_0099F6E0, 0.0f);
        s->e40[i].c = func_002A37F0(s, p, D_0099F700, i, D_0099F6E8, 0.0f);
        s->e40[i].d = func_002A37F0(s, p, D_0099F700, i, D_0099F6F0, 0.0f);
        s->e40[i].e = func_002A37F0(s, p, D_0099F700, i, D_0099F720, 0.0f);
    }
    for (u32 i = 0; i < 3; i++) {
        s->e100[i].a = func_002A37F0(s, p, D_0099F728, i, D_0099F738, 30.0f);
        s->e100[i].b = func_002A37F0(s, p, D_0099F728, i, D_0099F740, 20.0f);
    }
    for (u32 i = 0; i < 3; i++) {
        s->e118[i].a = func_002A37F0(s, p, D_0099F748, i, D_0099F738, 150.0f);
        s->e118[i].b = func_002A37F0(s, p, D_0099F748, i, D_0099F740, 900.0f);
    }
    s->u130 = func_002A46F0(s, p, D_0099F760, 0, D_0099F778, 0);
    s->u134 = func_002A46F0(s, p, D_0099F760, 0, D_0099F780, 0);
    s->u138 = func_002A46F0(s, p, D_0099F788, 0, D_0099F798, 0);
    s->u13C = func_002A46F0(s, p, D_0099F788, 0, D_0099F7A0, 0);
    s->u140 = func_002A46F0(s, p, D_0099F788, 0, D_0099F7A8, 0);
}
