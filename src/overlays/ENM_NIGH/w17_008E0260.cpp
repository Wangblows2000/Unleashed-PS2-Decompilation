/* w17: ENM_NIGH 0x008E0260, 180 bytes. Copy the matrix returned by a virtual call on the argument, derive two vectors from it, combine them with a half-scale helper and apply the result back to the matrix, store the matrix into the receiver; returns 0; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct W17M {
    f32 m[16];
    W17M() {}
    W17M(const W17M& o) { func_001FA490(this, &o); }
    W17M& operator=(const W17M& o) { func_001FA490(this, &o); return *this; }
};
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct W17Arg {
    u8 pad[0x1C];
    virtual W17M* f0(); virtual W17M* f1(); virtual W17M* f2(); virtual W17M* f3(); virtual W17M* f4(); virtual W17M* f5(); virtual W17M* f6(); virtual W17M* f7(); virtual W17M* f8(); virtual W17M* f9(); virtual W17M* f10(); virtual W17M* f11(); virtual W17M* f12(); virtual W17M* f13(); virtual W17M* f14(); virtual W17M* f15(); virtual W17M* f16(); virtual W17M* f17(); virtual W17M* f18(); virtual W17M* f19(); virtual W17M* f20(); virtual W17M* f21(); virtual W17M* f22(); virtual W17M* f23(); virtual W17M* f24();
};
extern "C" CVector_ENM_NIGH func_001F9CF0(W17M* m);
extern "C" CVector_ENM_NIGH func_001F9D00(W17M* m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_001F9D70(W17M* m, const CVector_ENM_NIGH& v);
extern "C" s32 func_008E0260(W17M* self, W17Arg* arg) {
    W17M m = *arg->f24();
    CVector_ENM_NIGH a = func_001F9CF0(&m);
    CVector_ENM_NIGH b = func_001F9D00(&m);
    func_001F9D70(&m, func_008D1D10(b, func_008D29B0(a, 0.5f)));
    *self = m;
    return 0;
}
