#include "common.h"
struct Q { u8 b[0x40]; };
struct M { u8 u0[0x594]; s32 u594; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, void*, s32);
extern "C" void func_0039CCF0(s32, s32, Q*, void*);
extern "C" void func_001FA090(Q*, f32, f32, f32);
extern void* D_00873234;
extern s8 D_00874464;
extern u8 D_009A02A0[];
extern u8 D_009A0290[];
extern s32 D_0099D600[];
struct O { M* u0; u8 pp[0x2C - 4]; f32 u2C; f32 u30; f32 u34; f32 u38; f32 u3C; u8 p[0x58 - 0x40]; s32 u58; s32 u5C; s32 u60; s32 u64; u8 u68; u8 u69; };
extern "C" void func_0098AA40(O* s) {
    s->u68 = 1;
    s->u69 = 1;
    s->u58 = 2;
    s->u30 = s->u2C;
    s->u34 = 0.0f;
    s->u38 = 0.0f;
    s->u3C = 0.0f;
    s->u2C = s->u34;
    s->u60 = 0;
    Q q;
    func_0039CCF0(s->u0->u594, D_0099D600[s->u64], &q, (u8*)s->u0 + 0x4D0);
    func_001FA090(&q, 20.0f, 20.0f, 20.0f);
    if (!D_00873234) {
        if (!D_00874464) {
            func_002AF3C0(D_009A02A0);
            __register_global_object(D_009A02A0, (void*)func_002AF400, D_009A0290);
            D_00874464 = 1;
        }
        D_00873234 = D_009A02A0;
    }
    s->u5C = func_002AF780(D_00873234, 0xF2, &q, s->u0, 0);
}
