#include "common.h"
struct M;
extern "C" void func_001FA490(M* d, const M* s);
struct M { char b[0x40]; M(const M& o) { func_001FA490(this, &o); } } __attribute__((aligned(16)));
struct Q4 { f32 x, y, z, w; };
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
struct E { f32 x, y, z; s32 k; };
struct S { char pad[0xC]; E arr[1][8]; };
extern "C" void* D_00872CE8;
extern "C" void* func_000F01E0(void* a, s32 i);
extern "C" M func_005182E0(void* p);
extern "C" CVector func_001DA790(const M* m, const CVector& v);
extern "C" CVector func_000DB420(CVector& a, const CVector& b);
extern "C" void func_001F9D70(M* m, const CVector& v);
extern "C" M func_001FA2C0(s32 k);
extern "C" M func_001FA500(const M& a, const M& b);
extern "C" Q4 func_001F8B90(const M& m);
extern "C" void func_002F6340(S* s, CVector* out, Q4* q, s32 i, s32 j, const M* mat) {
    M m = func_005182E0(func_000F01E0(D_00872CE8, i));
    E* e = &s->arr[i][j];
    CVector c(e->x, e->y, e->z);
    func_000DB420(*out, func_001DA790(mat, c));
    M m2(*mat);
    func_001F9D70(&m2, CVector(0.0f, 0.0f, 0.0f));
    const M& r = func_001FA500(m2, func_001FA2C0(e->k));
    *q = func_001F8B90(r);
}
