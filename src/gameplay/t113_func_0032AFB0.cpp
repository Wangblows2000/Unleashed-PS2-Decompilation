#include "common.h"
class CVector;
extern "C" void func_00517E30(CVector* r, void* p);
class CVector { public: f32 x, y, z; CVector() {} CVector(void* p) { func_00517E30(this, p); } CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
typedef CVector V;
struct M { f32 m[16]; };
extern "C" void func_001FA490(M* d, const void* s);
struct Mat { M m; Mat(const void* s) { func_001FA490(&m, s); } };
class CMessage { public: s32 a; s32 b; s32 c; CMessage() : a(0) {} virtual ~CMessage() {} virtual void v1() = 0; };
class Message_MsgGetSonicGearType : public CMessage { public: s32* out; Message_MsgGetSonicGearType(s32* p) : out(p) {} virtual void v1(); s32 get() { return *out; } };
class Obj { public: u8 pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void accept(CMessage* v); };
extern u8* D_00872F48;
extern f32 D_008719E8;
extern f32 D_008719FC;
extern f32 D_00871A00;
extern "C" {
Obj* func_001ED790(void* a, s32 b, s32 c);
V func_001FA590(const M* m, const V* v);
V func_001FA620(const M* m, const V* v);
V func_000DB420(void* d, const V* s);
V func_001F9510(const V* a, void* b, f32 f);
void Vec3_Normalize(void* p);
V func_000ED2F0(void* a, void* b);
f32 func_0067B4B8(f32 a, f32 b);
}
extern "C" void func_0032AFB0(u8* self) {
    s32 res;
    Obj* o = func_001ED790(D_00872F48, 0, 0);
    Mat m(D_00872F48 + 0x120);
    {
        Message_MsgGetSonicGearType vis(&res);
        if (o) o->accept(&vis);
        res = vis.get();
    }
    func_000DB420(self + 0x90, &func_001FA590(&m.m, &V(self + 0x64)));
    func_000DB420(self + 0xA0, &func_001FA620(&m.m, &V(self + 0x70)));
    func_000DB420(self + 0xA0, &func_001F9510(&V(0.0f, 1.0f, 0.0f), self + 0xA0, D_008719E8));
    Vec3_Normalize(self + 0xA0);
    func_000DB420(self + 0xB0, &func_001FA590(&m.m, &V(self + 0x7C)));
    if (res == 0) *(f32*)(self + 0xC0) = D_008719FC; else *(f32*)(self + 0xC0) = D_00871A00;
    V g = func_000ED2F0(self + 0xB0, self + 0x90);
    *(f32*)(self + 0xC4) = 57.29579162597656f * func_0067B4B8(g.x, g.z);
}
