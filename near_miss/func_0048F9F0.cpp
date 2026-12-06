// near miss: 55/75, mul.s operand order (f0*f1 vs f1*f0) in scale only
#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector(void* p);
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
class CC_001FA490 { public: char b[0x40]; CC_001FA490(const CC_001FA490&); };
struct Q48 { f32 v[4]; };
class UnkVirt_0048F9F0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual char* v10();
};
extern "C" UnkVirt_0048F9F0* D_00872CAC;
extern "C" void func_00517E30(CVector*, void*);
inline CVector::CVector(void* p) { func_00517E30(this, p); }
extern "C" CC_001FA490 func_001FA500(void*, void*);
extern "C" CVector func_001F9D00(const CC_001FA490&);
extern "C" CVector func_000ED2F0(const CVector&, const CVector&);
extern "C" Q48 func_001F8BE0(const CVector&, const CVector&);
extern "C" CC_001FA490 func_001F8A30(const Q48&);
extern "C" void func_001F9D70(CC_001FA490*, const CVector&);
extern "C" void func_001FA090(CC_001FA490*, f32, f32, f32);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9580(CC_001FA490*, void*, u32, s32);
static inline void sc(CC_001FA490* m, f32 f) { func_001FA090(m, f, f, f); }
struct T48F9F0 {
    char pad0[0x50];
    char o50[0x190 - 0x50];
    char o190[0x1AC - 0x190];
    char* p1AC;
    char pad1B0[0x1E0 - 0x1B0];
    char o1E0[0x40];
    char o220[0x40];
    char pad260[0x20];
    f32 f280;
};
extern "C" void func_0048F9F0(T48F9F0* s) {
    f32 f;
    if (s->f280 > 0.0f) {
        CVector pos(D_00872CAC->v10() + 0xAC);
        CVector t = func_001F9D00(func_001FA500(s->o1E0, s->o220));
        CC_001FA490 m = func_001F8A30(func_001F8BE0(CVector(0.0f, 0.0f, 1.0f), func_000ED2F0(pos, t)));
        func_001F9D70(&m, t);
        f = *(f32*)(s->p1AC + 0x10);
        f = 4.0f * f;
        func_001FA090(&m, f, f, f);
        func_000D9530(s->o190);
        func_000D9580(&m, s->o50, 0x80000000, 0);
    }
}
