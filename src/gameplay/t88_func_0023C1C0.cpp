#include "common.h"
struct Cam { char pad[0xA4]; f32 xA4; };
class UnkVirt_0023C1C0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Cam* v10();
};
extern UnkVirt_0023C1C0* D_00872CAC;
struct X { char pad[0x10]; char x10[0x44]; s32 x54; char pad2[0x70 - 0x58]; u32 x70; };
struct S { u8 b0; X* x4; char pad[0x68 - 8]; u8 b68; char pad2[3]; char x6C[4]; };
struct St { s32 a; s32 b; };
struct Col { u8 c[4]; };
struct V3 { f32 x, y, z; };
extern "C" void func_000E1290(void* p);
extern "C" void func_000DED40(St* st, u32 f);
extern "C" void func_000DEF40(V3* v, Col* c, void* p);
extern "C" void func_000DF240();
inline bool has(S* s, u32 m) {
    if (s->b0) {
        if (s->x4) return (s->x4->x70 & m) != 0;
    }
    return false;
}
extern "C" void func_0023C1C0(S* s) {
    if (has(s, 3)) {
        if (!s->b68) {
            if (has(s, 4)) s->b68 = 1;
        }
    } else {
        s->b68 = 0;
    }
    if (s->b68) {
        X* p = s->x4;
        St st;
        st.a = p->x54;
        st.b = 0;
        func_000E1290(p->x10);
        func_000DED40(&st, 0x30000110);
        Col c = { { 0xFF, 0xFF, 0xFF, 0xFF } };
        V3 v[4] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 448.0f, 0.0f }, { 512.0f, 0.0f, 0.0f }, { 512.0f, 448.0f, 0.0f } };
        v[0].z = -D_00872CAC->v10()->xA4;
        func_000DEF40(v, &c, s->x6C);
        func_000DF240();
    }
}
