#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0();
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001F94C0(C_0084A2C0* v);
inline C_0084A2C0::C_0084A2C0() { func_001F94C0(this); }
class UnkVirt_002BF7C0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void* v4();
};
struct Ray { s32 a; };
struct Hit { C_0084A2C0 p; C_0084A2C0 n; UnkVirt_002BF7C0* o; };
struct Tag { char b[0x10]; };
struct Self { char pad[0x118]; s32 x118; char p11C[0x124 - 0x11C]; s32 x124; };
extern "C" void* D_00872F48;
extern "C" void* func_001ECFA0(void* p);
extern "C" void func_00201E80(Ray* r, void* v);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& d, const C_0084A2C0& s);
extern "C" s32 func_00201EA0(Ray* r, Hit* h, C_0084A2C0* c, void* a, s32 m);
extern "C" void* func_00201C00(UnkVirt_002BF7C0* o);
extern "C" s32 func_0010BB70(void* p);
struct CC_001FE730 { char b[0x10]; CC_001FE730(int n); };
extern "C" s32 func_001FF2B0(const CC_001FE730& a, void* b);
extern "C" s32 func_002BF7C0(Self* self, const C_0084A2C0& pos, void* arg) {
    Ray r;
    func_00201E80(&r, func_001ECFA0(D_00872F48));
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c;
    func_000DB420(c, func_000ED300(pos, C_0084A2C0(0.0f, 1.2f, 0.0f)));
    s32 m = self->x124;
    Hit hit;
    if (func_00201EA0(&r, &hit, &c, arg, m)) {
        s32 id = func_0010BB70(func_00201C00(hit.o));
        if (id == self->x118) return 1;
        if (func_001FF2B0(CC_001FE730(0x35), hit.o->v4())) return 0;
    }
    return 1;
}
