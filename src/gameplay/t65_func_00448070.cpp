#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
class C_0084A630 {
public:
    s32 f0;
    s32 f4;
    s32 f8;
    C_0084A630() : f0(0) {}
    virtual ~C_0084A630() {}
};
struct E {};
class C_00859540 : public C_0084A630 {
public:
    E* e;
    void* p;
    C_0084A2C0* a;
    C_0084A2C0* b;
    C_00859540(E* e_, void* p_, C_0084A2C0* a_, C_0084A2C0* b_) : e(e_), p(p_), a(a_), b(b_) {}
    virtual ~C_00859540() {}
};
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_00448070 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14)
    virtual void w0(); virtual void w1(); virtual void w2();
    virtual void call(C_0084A630* f);
};
extern void* D_00872F48;
extern "C" UnkVirt_00448070* func_001ED790(void* a, s32 b, s32 c);
extern "C" void func_00448070(void* self, void* p) {
    E e;
    C_0084A2C0 a;
    C_0084A2C0 b;
    UnkVirt_00448070* o = func_001ED790(D_00872F48, 0, 0);
    if (o) {
        C_00859540 f(&e, p, &a, &b);
        o->call(&f);
    }
}
