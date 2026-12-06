#include "common.h"
struct SA { char a[0x20]; };
struct SB { char b[4]; };
struct H { char pad[4]; s16 sz; };
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct S : SA, SB {
    char p24[0x520 - 0x24];
    CVector v520;
    CVector v530;
    const CVector& a() const { return v520; }
    const CVector& b() const { return v530; }
};
extern "C" void* D_00872F58;
extern "C" void* D_00872FAC;
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpSphereShape_Construct(H* o, f32 x);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" CVector D_007C2DC0;
class CC_CCharacterProxy {
public:
    char pad[0x1B0];
    CC_CCharacterProxy(SB*, void*, const CVector&, const CVector&, void*, const CVector&);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void func_00213000(CC_CCharacterProxy*, f32);
extern "C" void func_00213010(CC_CCharacterProxy*);
extern "C" void func_002115A0(CC_CCharacterProxy*, const CVector&);
extern "C" void func_00211700(CC_CCharacterProxy*, const CVector&);
extern "C" void func_00378650(S* t, f32 x) {
    char* s = (char*)t;
    H* o = func_00552A30(D_00872F58, 0x20, 0x26);
    o->sz = 0x20;
    if (o) o = (H*)hkpSphereShape_Construct(o, x);
    *(void**)(s + 0x598) = o;
    void* g = D_00872FAC;
    *(CC_CCharacterProxy**)(s + 0x59C) = new CC_CCharacterProxy(t, *(void**)(s + 0x598), t->a(), t->b(), g, CVector(0.0f, 0.0f, 0.0f));
    func_00213000(*(CC_CCharacterProxy**)(s + 0x59C), 0.1f);
    func_00213010(*(CC_CCharacterProxy**)(s + 0x59C));
    func_002115A0(*(CC_CCharacterProxy**)(s + 0x59C), CVector(0.0f, 0.0f, 0.0f));
    func_00211700(*(CC_CCharacterProxy**)(s + 0x59C), D_007C2DC0);
}
