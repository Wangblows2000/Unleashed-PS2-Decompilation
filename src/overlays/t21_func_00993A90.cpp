#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
struct H { u8 hit; u8 pad[15]; CVector_MORAY n; CVector_MORAY p; u8 tail[0x10]; H() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {} };
class O;
extern "C" void func_00212DD0(O* o, const void* v);
extern "C" void func_002119A0(O* o, const void* v);
extern "C" void func_0020F470(O* o, f32 v);
extern "C" CVector_MORAY func_00212E20(O* o);
extern "C" CVector_MORAY func_00212E90(O* o);
extern "C" CVector_MORAY func_00993C90(const void* v);
extern "C" CVector_MORAY func_001F93C0(const CVector_MORAY* v);
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
extern "C" void func_00211A00(O* o, H* h, const CVector_MORAY* v, s32 a, f32 f);
extern "C" f32 func_001F9300(const CVector_MORAY* a, const CVector_MORAY* b);
extern "C" f32 func_0067B488(f32 v);
class S {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34();
    virtual void v35(const CVector_MORAY& a, const CVector_MORAY& b);
    u8 p20[0x520 - 0x20]; u8 u520[0x610 - 0x520]; u8 u610[0x5DC - 0x5DC];
};
struct T { u8 p0[0x520]; u8 u520[0x5DC - 0x520]; O* u5DC; u8 p5E0[0x610 - 0x5E0]; u8 u610[0x10]; };
extern "C" void func_00278B40(S* s, CVector_MORAY* v);
extern "C" void func_00993A90(S* s0) {
    T* t = (T*)s0;
    if (t->u5DC == 0) return;
    func_00212DD0(t->u5DC, t->u520);
    func_002119A0(t->u5DC, t->u610);
    func_0020F470(t->u5DC, 0.016666668f);
    CVector_MORAY v = func_00212E20(t->u5DC);
    H h;
    CVector_MORAY a = func_00993C90(t->u610);
    func_00984220(&a, &func_001F93C0(&a));
    func_00211A00(t->u5DC, &h, &func_00993C90(&a), 1, 0.016666668f);
    if (h.hit) {
        s32 ang = (s32)(10430.381f * func_0067B488(func_001F9300(&h.n, &CVector_MORAY(0.0f, 1.0f, 0.0f))));
        if (!(ang < 8192.0f)) {
            s0->v34();
        } else {
            s0->v35(func_00212E90(t->u5DC), CVector_MORAY(h.n));
        }
        return;
    }
    func_00278B40(s0, &v);
}
