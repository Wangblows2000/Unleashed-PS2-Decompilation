#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
class UnkVirt_001DC4E0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(void* p);
};
struct S1DC { char pad[0xD0]; void* mD0; char pad1[4]; UnkVirt_001DC4E0* mD8; char pad2[4]; void* mE0; char pad3[0x30]; void* m114; char pad4[0xCCC]; void* mDE4; void* mDE8; void* mDEC; };
extern f32 D_00872F28;
extern f32 D_008711E0;
extern void* D_00872F94;
extern "C" {
f32 func_00213010(void* p);
s32 func_00167510(void* a, u32* out, f32* scale, s32 id);
f32 func_00167660(u32 a);
void func_0018B650(S1DC* s, f32 f);
void func_002115A0(void* p, const V& v);
void func_00213270(void* p, void* q);
void func_001CA090(void* p, s32 k);
f32 func_0018B640(S1DC* s);
void func_0018B620(S1DC* s, f32 f);
}
extern "C" void func_001DC4E0(S1DC* s, s32 k) {
    void* d = s->mD0;
    f32 y = func_00213010(s->mD8) + 2.0f * D_008711E0;
    switch (k) {
    case 0: {
        u32 h;
        f32 sc;
        f32 lim;
        if (func_00167510(s->m114, &h, &sc, 0x4C)) lim = sc * func_00167660(h);
        else lim = D_00872F28;
        func_0018B650(s, lim);
        s->mD8->v9(s->mE0);
        func_002115A0(s->mD8, V(0.0f, y, 0.0f));
        func_00213270(s->mD8, s->mDE4);
        break;
    }
    case 1: {
        u32 h;
        f32 sc;
        f32 lim;
        if (func_00167510(s->m114, &h, &sc, 0x4D)) lim = sc * func_00167660(h);
        else lim = D_00872F28;
        func_0018B650(s, lim);
        s->mD8->v9(s->mE0);
        func_002115A0(s->mD8, V(0.0f, y, 0.0f));
        func_00213270(s->mD8, s->mDE8);
        break;
    }
    case 2: {
        u32 h;
        f32 sc;
        f32 lim;
        if (func_00167510(s->m114, &h, &sc, 0x4C)) lim = sc * func_00167660(h);
        else lim = D_00872F28;
        func_0018B650(s, lim);
        s->mD8->v9(s->mE0);
        func_002115A0(s->mD8, V(0.0f, y, 0.0f));
        func_00213270(s->mD8, s->mDEC);
        break;
    }
    case 3:
        s->mD8->v9(D_00872F94);
        break;
    }
    func_001CA090(d, k);
    func_0018B620(s, func_0018B640(s));
}
