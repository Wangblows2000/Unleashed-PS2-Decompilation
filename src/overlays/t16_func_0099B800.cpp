#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    virtual ~CVector_PHOENIX() {}
};
struct V4 { f32 x, y, z, w; };
extern "C" void func_001F94D0(CVector_PHOENIX* v, f32 k);
extern "C" void func_001F92E0(CVector_PHOENIX* d, const CVector_PHOENIX& s);
extern "C" V4 func_001F8E60(const CVector_PHOENIX& a, const CVector_PHOENIX& b, const CVector_PHOENIX& c);
extern "C" void func_00279180(void* s);
extern "C" void func_0023B010(void* s, void* q);
extern "C" void func_002784C0(void* s);
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
};
class O : public B {
public:
    char p0[0x4D0 - 0x20]; u8 u4d0[0x50]; CVector_PHOENIX u520; V4 u530; char p1[0x5A0 - 0x540]; CVector_PHOENIX u5a0;
};
extern "C" void func_0099B800(O* s, f32 dt) {
    CVector_PHOENIX v(s->u5a0);
    func_001F94D0(&v, 0.01f);
    func_001F92E0(&s->u5a0, v);
    const V4& r = func_001F8E60(CVector_PHOENIX(0.0f, 1.0f, 0.0f), s->u5a0, CVector_PHOENIX(0.0f, 1.0f, 0.0f));
    s->u530 = r;
    f32 k = dt / 60.0f;
    CVector_PHOENIX t(s->u5a0.x * k, s->u5a0.y * k, s->u5a0.z * k);
    func_001F92E0(&s->u520, t);
    s->v34();
    func_00279180(s);
    func_0023B010(s, s->u4d0);
    func_002784C0(s);
}
