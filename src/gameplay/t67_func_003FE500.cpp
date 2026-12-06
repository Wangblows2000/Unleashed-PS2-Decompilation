#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct Tb { f32 f; char pad[0x18]; };
extern "C" Tb D_007F5EB0[];
extern "C" CVector func_001F9CF0(const void*);
extern "C" CVector func_001F93C0(const CVector&);
extern "C" CVector func_0016F6D0(f32, const CVector&);
extern "C" CVector func_000DB420(CVector*, const CVector&);
struct S { char pad[0xC0]; char c0[0xE0]; s32 idx; };
extern "C" CVector func_003FE500(S* s) {
    CVector v;
    func_000DB420(&v, func_0016F6D0(D_007F5EB0[s->idx].f, func_001F93C0(func_001F9CF0(s->c0))));
    return v;
}
