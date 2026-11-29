#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern void* D_00873234;
extern s8 D_00874408;
extern u8 D_0099C5D0[];
extern u8 D_0099C5C0[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_00874408) {
            func_002AF3C0(D_0099C5D0);
            __register_global_object(D_0099C5D0, (void*)func_002AF400, D_0099C5C0);
            D_00874408 = 1;
        }
        D_00873234 = D_0099C5D0;
    }
    return D_00873234;
}
struct L {
    s32 u0; s32 u4; s32 u8; s32 uC; s32 u10; f32 x14, y18, z1C; s32 i20, i24, i28;
    L() { char* q = (char*)this; int n = 0x2C; if (q) { do { *q++ = 0; } while (--n); } }
};
struct O { u8 p0[0x4D0]; u8 u4D0[0xC4]; void* u594; u8 p1[0x1080 - 0x598]; u8 u1080[4]; s32 u1084; L* u1088; };
extern "C" void func_0098C600(void*, L*, s32, L*);
struct M { u8 b[0x40]; };
extern "C" void func_001FA0A0(M*);
extern "C" void func_001F9D70(M*, void*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_00985ED0(O* s, s32 id, void* p, s32 f0, f32 a, f32 b, f32 c, f32 d, f32 e, f32 g, f32 h) {
    u8 f = f0;
    M q;
    if (f == 1) {
        func_001FA0A0(&q);
        func_001F9D70(&q, p);
        func_001FA090(&q, h, h, h);
    }
    L l;
    l.u8 = (s32)p;
    l.uC = func_002AF780(mgr(), id, &q, 0, 1);
    l.u10 = id;
    l.x14 = a;
    l.y18 = b;
    l.z1C = c;
    l.i20 = (s32)(182.04443359375f * d);
    l.i24 = (s32)(182.04443359375f * e);
    l.i28 = (s32)(182.04443359375f * g);
    if (!f) {
        func_0098C600(s->u1080, &s->u1088[s->u1084], 1, &l);
    }
}
