#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern void* D_00873234;
extern s8 D_00874464;
extern u8 D_009A02A0[];
extern u8 D_009A0290[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_00874464) {
            func_002AF3C0(D_009A02A0);
            __register_global_object(D_009A02A0, (void*)func_002AF400, D_009A0290);
            D_00874464 = 1;
        }
        D_00873234 = D_009A02A0;
    }
    return D_00873234;
}
struct M40 { u8 b[0x40]; };
struct P5C { char p[0x4D0]; M40 u4D0; char p2[0x594 - 0x510]; void* u594; };
struct O { char p[0x5C]; P5C* u5C; char p2[0xA0 - 0x60]; s32 h[6]; };
extern "C" s32 func_0039CCF0(void*, s32, M40*, M40*);
extern "C" void func_001FA0D0(M40*, f32, f32, f32);
extern "C" void func_001FA090(M40*, f32, f32, f32);
extern "C" s32 func_002AF780(void* mgr, s32 id, M40* m, void* o, s32 b);
extern "C" s32 D_0099D790[];
extern "C" const f32 D_0099D1D0[3];
extern "C" void func_0098F8E0(O* s) {
    for (u32 i = 0; i < 6; i++) {
        M40 m;
        func_0039CCF0(s->u5C->u594, D_0099D790[i], &m, &s->u5C->u4D0);
        func_001FA0D0(&m, D_0099D1D0[0], D_0099D1D0[1], D_0099D1D0[2]);
        func_001FA090(&m, 30.0f, 30.0f, 30.0f);
        s->h[i] = func_002AF780(mgr(), 0xF0, &m, s->u5C, 0);
    }
}
