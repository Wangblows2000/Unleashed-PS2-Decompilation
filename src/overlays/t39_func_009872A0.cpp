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
struct M { u8 b[0x40]; };
struct O {
    u8 p0[0x4D0]; M m4D0; u8 p510[0x594 - 0x510]; void* u594; u8 p1[0xE74 - 0x598]; f32 fE74;
    u8 pE78[0xE80 - 0xE78]; u8 uE80[0xF00 - 0xE80]; u8 uF00[0x1080 - 0xF00]; u8 u1080[4]; s32 u1084; L* u1088;
};
extern "C" void func_0098C600(void*, L*, s32, L*);
static inline void emit(O* s, s32 id, void* m, s32 f, f32 a, f32 b, f32 c, f32 d, f32 e, f32 g) {
    L l;
    l.u4 = (s32)m;
    l.uC = func_002AF780(mgr(), id, m, 0, 1);
    l.u10 = id;
    l.x14 = a;
    l.y18 = b;
    l.z1C = c;
    l.i20 = (s32)(182.04443359375f * d);
    l.i24 = (s32)(182.04443359375f * e);
    l.i28 = (s32)(182.04443359375f * g);
    if (!(u8)f) {
        func_0098C600(s->u1080, &s->u1088[s->u1084], 1, &l);
    }
}
extern "C" char D_0099A2F0[];
extern "C" char D_0099A2C0[];
extern "C" void func_001FA490(void*, const void*);
extern "C" s32 func_00681890(const char*, const char*);
extern "C" s32 func_0039CCF0(void*, const char*, M*, M*);
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" void func_00989590(O*, s32, s32, s32, void*);
extern "C" void func_009872A0(O* s) {
    s->fE74 = 1.0f;
    M m;
    if (s->u594 == 0 || !func_00681890(D_0099A2F0, D_0099A2C0) || !func_0039CCF0(s->u594, D_0099A2F0, &m, &s->m4D0)) {
        func_001FA490(&m, &s->m4D0);
    }
    func_001FA0D0(&m, 0.0f, 11.0f, 0.0f);
    {
        L l;
        l.u4 = (s32)&m;
        l.uC = func_002AF780(mgr(), 0xBA, &m, 0, 1);
        l.u10 = 0xBA;
        l.x14 = 0.0f; l.y18 = 0.0f; l.z1C = 0.0f;
        l.i20 = 0; l.i24 = 0; l.i28 = 0;
    }
    {
        L l;
        l.u4 = (s32)s->uE80;
        l.uC = func_002AF780(mgr(), 0xB0, s->uE80, 0, 1);
        l.u10 = 0xB0;
        l.x14 = 0.0f; l.y18 = 20.0f; l.z1C = 0.0f;
        l.i20 = 0x7FFF; l.i24 = 0; l.i28 = 0;
        func_0098C600(s->u1080, &s->u1088[s->u1084], 1, &l);
    }
    {
        L l;
        l.u4 = (s32)s + 0xE80;
        l.uC = func_002AF780(mgr(), 0xC0, s->uE80, 0, 1);
        l.u10 = 0xC0;
        l.x14 = 0.0f; l.y18 = 1.0f; l.z1C = 0.0f;
        l.i20 = 0x7FFF; l.i24 = 0; l.i28 = 0;
        func_0098C600(s->u1080, &s->u1088[s->u1084], 1, &l);
    }
    func_00989590(s, 0x724AE, 1, -1, 0);
    func_00989590(s, 0x1824AE, 3, 4, s->uF00);
}
