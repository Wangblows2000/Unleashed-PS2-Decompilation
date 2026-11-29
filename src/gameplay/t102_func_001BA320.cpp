#include "common.h"
// Scales the controlled object's velocity toward a target speed, then picks the next state (TENTATIVE roles).
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
class UnkVirt_001BA320 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual int v11(); virtual void v12();
};
struct T102O { char pad[0x114]; int h114; };
extern f32 D_00872EE8;
extern "C" T102O* func_00164070(void* self);
extern "C" f32 func_00164080(void* self);
extern "C" int func_00167510(int h, int* a, f32* b, int n);
extern "C" f32 func_00167660(int a);
extern "C" C_0084A2C0 func_001842C0(void* o);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0* v);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0* v, f32 s);
extern "C" f32 func_0017F480(void* o);
extern "C" void func_00183560(void* o, const C_0084A2C0* v);
extern "C" void func_001856E0(void* o, int s);
extern "C" void func_001BA320(UnkVirt_001BA320* self) {
    T102O* o = func_00164070(self);
    int a1;
    f32 b1;
    int a2;
    f32 b2;
    int a3;
    f32 b3;
    f32 p1;
    if (func_00167510(o->h114, &a1, &b1, 0xCD)) p1 = b1 * func_00167660(a1);
    else p1 = D_00872EE8;
    if (func_00164080(self) < p1) {
        C_0084A2C0 v = func_001842C0(o);
        f32 p2;
        if (func_00167510(o->h114, &a2, &b2, 0xCD)) p2 = b2 * func_00167660(a2);
        else p2 = D_00872EE8;
        f32 t = func_00164080(self) / p2;
        f32 k = (1.0f < t) ? 1.0f : t;
        f32 p3;
        if (func_00167510(o->h114, &a3, &b3, 0xCC)) p3 = b3 * func_00167660(a3);
        else p3 = D_00872EE8;
        C_0084A2C0 n = func_0016FF70(&v);
        C_0084A2C0 s = func_0016F6D0(&n, (1.0f - k) * p3);
        C_0084A2C0 r = func_0016F6D0(&s, func_0017F480(o));
        func_00183560(o, &r);
    }
    if (self->v11()) func_001856E0(o, 0x26);
    else self->v12();
}
