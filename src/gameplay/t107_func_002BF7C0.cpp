#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector();
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
extern "C" void func_001F94C0(CVector* v);
inline CVector::CVector() { func_001F94C0(this); }
class UnkVirt_002BF7C0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void* v4();
};
struct Ray { s32 a; };
struct Hit { CVector p; CVector n; UnkVirt_002BF7C0* o; };
struct Tag { char b[0x10]; };
struct Self { char pad[0x118]; s32 x118; char p11C[0x124 - 0x11C]; s32 x124; };
extern "C" void* D_00872F48;
extern "C" void* func_001ECFA0(void* p);
extern "C" void func_00201E80(Ray* r, void* v);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" CVector func_000DB420(CVector& d, const CVector& s);
extern "C" s32 func_00201EA0(Ray* r, Hit* h, CVector* c, void* a, s32 m);
extern "C" void* func_00201C00(UnkVirt_002BF7C0* o);
extern "C" s32 func_0010BB70(void* p);
struct CC_001FE730 { char b[0x10]; CC_001FE730(int n); };
extern "C" s32 func_001FF2B0(const CC_001FE730& a, void* b);
extern "C" s32 func_002BF7C0(Self* self, const CVector& pos, void* arg) {
    Ray r;
    func_00201E80(&r, func_001ECFA0(D_00872F48));
    CVector a;
    CVector b;
    CVector c;
    func_000DB420(c, func_000ED300(pos, CVector(0.0f, 1.2f, 0.0f)));
    s32 m = self->x124;
    Hit hit;
    if (func_00201EA0(&r, &hit, &c, arg, m)) {
        s32 id = func_0010BB70(func_00201C00(hit.o));
        if (id == self->x118) return 1;
        if (func_001FF2B0(CC_001FE730(0x35), hit.o->v4())) return 0;
    }
    return 1;
}
