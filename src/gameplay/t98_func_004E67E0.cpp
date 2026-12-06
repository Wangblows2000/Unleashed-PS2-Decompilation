#include "common.h"
struct Cam { char pad[0xA4]; f32 xA4; };
class UnkVirt_004E67E0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Cam* v10();
};
extern UnkVirt_004E67E0* D_00872CAC;
extern "C" s32 D_0087C324[];
extern "C" s32 D_0087C328[];
struct St { s32 a; s32 b; };
struct Col { u8 c[4]; };
struct V3 { f32 x, y, z; };
struct S { f32 f0; char pad[4]; Col col; };
extern "C" void func_000DED40(St* st, u32 f);
extern "C" void func_000DEF40(V3* v, Col* c, void* p);
extern "C" void func_000DF240();
extern "C" void WorldFadeAdaptor_vfunc01(S* s) {
    if (s->f0 > 0.0f) {
        St st;
        st.a = 0;
        st.b = 0;
        u32 f = 0x10000100;
        if (s->f0 < 1.0f) f |= 0x10;
        func_000DED40(&st, f);
        Col c = s->col;
        V3 v[4] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, (f32)D_0087C328[0], 0.0f }, { (f32)D_0087C324[0], 0.0f, 0.0f }, { (f32)D_0087C324[0], (f32)D_0087C328[0], 0.0f } };
        c.c[3] = c.c[3] * s->f0;
        v[0].z = -D_00872CAC->v10()->xA4;
        func_000DEF40(v, &c, 0);
        func_000DF240();
    }
}
/* WorldFadeAdaptor_vfunc01 was func_004E67E0 (address 0x004E67E0); evidence: analysis/naming/names.csv */
