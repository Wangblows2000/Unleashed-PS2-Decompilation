#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector* v);
extern "C" void func_001F9760(CVector* d, const CVector* s);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
class UnkVirt_0043FF10 {
public:
    virtual u32 v0(); virtual u32 v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(f32 f); virtual void v6(); virtual void v7(); virtual f32 v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(u32 n, f32 f, CVector* a, CVector* b, CVector* c);
};
struct A { char pad[8]; UnkVirt_0043FF10* o; };
extern "C" void* func_00170A40();
extern "C" s32 func_004402E0(void* self, UnkVirt_0043FF10* o);
extern "C" bool CSonicContext_GetForwardPathController(void* w, CVector v, f32 f, void* p, A* a);
extern "C" s32 func_0043FF10(void* self, A* a, f32 dt) {
    void* w = func_00170A40();
    u32 n;
    UnkVirt_0043FF10* o = a->o;
    o->v5(dt);
    if (func_004402E0(self, o)) {
        n = o->v1() >> 1;
        CVector p0;
        CVector p1;
        CVector p2;
        o->v13(n, o->v8(), &p0, &p1, &p2);
        if (!CSonicContext_GetForwardPathController(w, p0, 30.0f, &a->o, a)) return 0;
    }
    return 1;
}
