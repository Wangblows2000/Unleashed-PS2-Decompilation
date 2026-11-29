#include "common.h"
struct V2_0098A750 { f32 x; f32 y; };
struct R_0098A750 { u8 u0[0x8C]; f32 u8C; };
struct O_0098A750 {
    u8 u0[0x994]; void* u994; u8 p8[0x9D8 - 0x998]; R_0098A750* u9D8; u8 p9[0x9F4 - 0x9DC]; s32 u9F4;
    u8 pa[0xA04 - 0x9F8]; s32 uA04; f32 uA08; f32 uA0C; s32 uA10;
    u8 p0[0xAE8 - 0xA14]; s32 uAE8; u8 p1[0xAF0 - 0xAEC]; f32 uAF0; f32 uAF4; V2_0098A750 uAF8;
    u8 p2[0xCE0 - 0xB00]; s32 uCE0; u8 p3[0x1110 - 0xCE4]; s32 u1110;
    u8 p4[0x11AC - 0x1114]; s32 u11AC; u8 p5[0x11B4 - 0x11B0]; s32 u11B4;
};
struct Out_0098A750 { u8 u0[0x60]; f32 u60; f32 u64; f32 u68; };
inline void set_0098A750(O_0098A750* s, f32 x, f32 y, s32 z) {
    if (s->u11AC == 1) {
        if (s->u11B4 >= 2) return;
        s->u11B4++;
    }
    s->uA08 = x;
    if (s->uA08 >= 0.0f) {
        s->uA0C = y;
        s->uA04 = 0;
    } else {
        s->uA0C = -1.0f;
        s->uA04 = 2;
    }
    s->uA10 = z;
}
struct P_0098A750 { f32 x; f32 y; f32 z; };
extern "C" s32 func_0098A750(O_0098A750* s, const P_0098A750* p) {
    P_0098A750 t = *p;
    if (*(s32*)&t.x == 0) {
        s->u11AC = *(s32*)&t.y;
        set_0098A750(s, 1.0f, 1000.0f, *(s32*)&t.z);
    } else if (*(s32*)&t.x == 1) {
        s->uA08 = 0.0f;
        s->uA0C = 0.0f;
    }
    return 1;
}
