#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
struct M { u8 b0; u8 p[3]; s32 w4; };
extern M* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_0087FBC0[];
extern "C" char* D_00872F48;
extern "C" s32 func_002C5000(s32, s32, s32, s32);
extern "C" s32 func_002C5D30(void*, void*, int, int, f32);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); } virtual ~C_0084A2C0() {} };
struct E { s16 h0; s16 h2; void* m4; s32 m8; u32 mC; f32 m10; f32 m14; char pad18[8]; f32 m20, m24, m28; char pad2C[0x14]; };
static inline M* getM() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            __register_global_object(D_00874A00, (void*)func_002C2570, D_0087FBC0);
            D_00872C2C = 1;
        }
        D_00873264 = (M*)D_00874A00;
    }
    return D_00873264;
}
extern "C" void func_00114ED0(void* unused, int n, E* e, f32 dt) {
    C_0084A2C0 pos(*(C_0084A2C0*)(D_00872F48 + 0xF0));
    C_0084A2C0 d;
    for (int i = 0; i < n; i++, e++) {
        if (e->h2 == -1) continue;
        if (e->m4 == 0) continue;
        if ((e->mC & 6) == 6) continue;
        f32 t = e->m14;
        if (!(t <= 0.0f)) {
            e->m14 = t - dt;
            continue;
        }
        d.x = pos.x - e->m20;
        d.y = pos.y - e->m24;
        d.z = pos.z - e->m28;
        if (d.x * d.x + d.y * d.y + d.z * d.z < e->m10) {
            if (e->m8 != -1) continue;
            e->m8 = func_002C5D30(e->m4, &e->m20, 0, 0, 500.0f);
            if (e->mC & 2) e->mC |= 4;
            e->m14 = 120.0f;
        } else {
            s32 h = e->m8;
            if (h == -1) continue;
            M* m = getM();
            if (m != 0 && m->b0 != 0 && m->w4 != 0) func_002C5000(m->w4, h, -1, -1);
            e->m8 = -1;
            e->m14 = 120.0f;
        }
    }
}
