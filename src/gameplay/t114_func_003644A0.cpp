#include "common.h"
class CVector;
extern "C" void func_001F9760(CVector* d, const CVector* s);
extern "C" void func_001F94C0(CVector* d);
extern "C" void func_00517E30(CVector* d, const f32* s);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const f32* s) { func_00517E30(this, s); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& s) { func_001F9760(this, &s); }
    virtual ~CVector() {}
};
struct M;
extern "C" void func_001FA490(M* d, const M* s);
struct M {
    f32 m[16];
    M(const M& s) { func_001FA490(this, &s); }
};
extern "C" {
extern char* D_00872F48;
extern const f32 D_007604A0[];
extern const f32 D_007604B0[];
extern const f32 D_007604C0[];
void* func_00164070(void*);
CVector func_001FA590(const M&, const CVector&);
CVector func_000DB420(CVector&, const CVector&);
f32 func_000F6AF0(void*);
void func_0027F460(void*, CVector, CVector, CVector, f32);
void func_00303660(void*, CVector, CVector, CVector, f32);
}
extern "C" void func_003644A0(char* self) {
    void* o = func_00164070(self);
    M m(*(M*)(D_00872F48 + 0x120));
    CVector pos;
    if (*(s32*)(self + 0x5C) == 0) {
        func_000DB420(pos, func_001FA590(m, CVector(D_007604A0)));
    } else {
        func_000DB420(pos, func_001FA590(m, CVector(D_007604B0)));
    }
    CVector v = func_001FA590(m, CVector(D_007604C0));
    func_0027F460(o, pos, CVector(0.0f, 1.0f, 0.0f), v, func_000F6AF0(self));
    func_00303660(o, pos, CVector(0.0f, 1.0f, 0.0f), v, func_000F6AF0(self));
}
