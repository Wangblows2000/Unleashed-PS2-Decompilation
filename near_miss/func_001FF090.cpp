// near miss: 45/80, stack slots of copies and ld/sd interleave order differ
#include "common.h"
struct B16 { u64 lo, hi; };
struct BQ {
    union { char c[16]; B16 v; };
    BQ() {}
    BQ(const B16& o) { v = o; }
    BQ& operator=(const B16& o) { v = o; return *this; }
    operator B16*() { return &v; }
} __attribute__((aligned(16)));
extern "C" void* D_00872F90;
extern "C" B16* func_001FF6F0(void*, s32);
extern "C" void func_00193BA0(B16*);
extern "C" B16* func_001FFF90(B16*, s32);
extern "C" B16* func_001FF660(B16*, s32);
extern "C" B16* func_001FF5E0(B16*, B16*);
extern "C" void* func_001FEE70(B16*, B16*);
static inline BQ id(const BQ& x) { return x; }
extern "C" void* func_001FF090(s32 x, B16* pa, B16* pb) {
    BQ a = *pa;
    BQ b = *pb;
    BQ r1, r2, z1, u1, z2, u2, w1, w2, t1, ta, t2, tb;
    B16* s = func_001FF6F0(D_00872F90, x);
    func_00193BA0(r1);
    func_001FFF90(t1, 0);
    r1 = t1;
    ta = a;
    u1 = *func_001FF660(ta, 0);
    w1 = s[0];
    z1 = *func_001FF5E0(w1, u1);
    r1 = id(z1);
    func_00193BA0(r2);
    func_001FFF90(t2, 0);
    r2 = t2;
    tb = b;
    u2 = *func_001FF660(tb, 0);
    w2 = s[1];
    z2 = *func_001FF5E0(w2, u2);
    r2 = id(z2);
    return func_001FEE70(r1, r2);
}
