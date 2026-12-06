#include "common.h"
struct Cam { char pad[0xA4]; f32 xA4; };
class UnkVirt_0025D4A0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Cam* v10();
};
extern UnkVirt_0025D4A0* D_00872CAC;
struct X { char pad[0x44]; s32 x44; };
struct S { char pad[0x64]; u8 b64; };
struct St { s32 a; s32 b; };
struct Col { u8 c[4]; };
struct V3 { f32 x, y, z; };
extern "C" char D_00880E70[];
extern "C" char D_00881030[];
extern "C" char* D_008730B0;
extern "C" char D_008730B4;
extern "C" void MovieManager_Construct(void* p);
extern "C" void MovieManager_Destruct();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" s32 func_0023BE20(void* p, s32 n);
extern "C" s32 func_0023BE90(void* p, s32 n);
extern "C" X* func_0023C130(void* p);
extern "C" void func_000DED40(St* st, u32 f);
extern "C" void func_000DEF40(V3* v, Col* c, void* p);
extern "C" void func_000DF240();
static inline char* inst() {
    if (D_008730B0 == 0) {
        if (D_008730B4 == 0) {
            MovieManager_Construct(D_00880E70);
            func_00539F80(D_00880E70, MovieManager_Destruct, D_00881030);
            D_008730B4 = 1;
        }
        D_008730B0 = D_00880E70;
    }
    return D_008730B0;
}
extern "C" void func_0025D4A0(S* s) {
    if (func_0023BE20(inst(), 0)) {
        if (!s->b64) {
            if (func_0023BE90(inst(), 0)) s->b64 = 1;
        }
    } else {
        s->b64 = 0;
    }
    if (s->b64) {
        X* p = func_0023C130(inst());
        St st;
        st.a = p->x44;
        st.b = 0;
        func_000DED40(&st, 0x30000110);
        Col c = { { 0xFF, 0xFF, 0xFF, 0xFF } };
        V3 v[4] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 480.0f, 0.0f }, { 640.0f, 0.0f, 0.0f }, { 640.0f, 480.0f, 0.0f } };
        v[0].z = -D_00872CAC->v10()->xA4;
        func_000DEF40(v, &c, 0);
        func_000DF240();
    }
}
