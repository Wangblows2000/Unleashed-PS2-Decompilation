#include "common.h"
extern "C" void func_001F94C0(void*);
struct G { u8 p[0x6F8]; s32 w6F8; };
extern u8 D_0086E170[];
struct E {
    u8 c0[0xC]; void* v0C; s32 f10, f14, f18, f1C, f20; u8 pad[0x30 - 0x24];
    u8 c30[0xC]; void* v3C; u8 c40[0xC]; void* v4C; u8 c50[0xC]; void* v5C; u8 c60[0xC]; void* v6C;
    s32 f70, f74; s32 f78, f7C; s32 f80, f84; s32 f88, f8C;
};
extern G* D_00872CE8;
extern "C" void func_00985ED0(s32, s32, void*, s32, f32, f32, f32, f32, f32, f32, f32);
extern "C" E* CVector_Construct5_DRAGOON(E* s, s32 a) {
    s->v0C = D_0086E170; func_001F94C0(s);
    s->f10 = 0; s->f14 = 0; s->f18 = a; s->f1C = 0; s->f20 = 0;
    s->v3C = D_0086E170; func_001F94C0(s->c30);
    s->v4C = D_0086E170; func_001F94C0(s->c40);
    s->v5C = D_0086E170; func_001F94C0(s->c50);
    s->v6C = D_0086E170; func_001F94C0(s->c60);
    s->f74 = 0; s->f7C = 0; s->f84 = 0x3F800000; s->f8C = 0;
    s->f1C = D_00872CE8->w6F8;
    func_00985ED0(s->f18, 0xBC, s, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    return s;
}
