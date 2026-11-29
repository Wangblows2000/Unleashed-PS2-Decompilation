#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
class UnkVirt_0043FF10 {
public:
    virtual u32 v0(); virtual u32 v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(f32 f); virtual void v6(); virtual void v7(); virtual f32 v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(u32 n, f32 f, C_0084A2C0* a, C_0084A2C0* b, C_0084A2C0* c);
};
struct A { char pad[8]; UnkVirt_0043FF10* o; };
extern "C" void* func_00170A40();
extern "C" s32 func_004402E0(void* self, UnkVirt_0043FF10* o);
extern "C" bool func_001E6690(void* w, C_0084A2C0 v, f32 f, void* p, A* a);
extern "C" s32 func_0043FF10(void* self, A* a, f32 dt) {
    void* w = func_00170A40();
    u32 n;
    UnkVirt_0043FF10* o = a->o;
    o->v5(dt);
    if (func_004402E0(self, o)) {
        n = o->v1() >> 1;
        C_0084A2C0 p0;
        C_0084A2C0 p1;
        C_0084A2C0 p2;
        o->v13(n, o->v8(), &p0, &p1, &p2);
        if (!func_001E6690(w, p0, 30.0f, &a->o, a)) return 0;
    }
    return 1;
}
