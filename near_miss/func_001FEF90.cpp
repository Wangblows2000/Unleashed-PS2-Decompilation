// near miss: 38/63, frame 0xC0 vs 0xE0 (two stack slots missing), final call arg order
/*
 * func_001FEF90 -- SLUS_218.46, 0x001FEF90, 252 bytes. Names are placeholders.
 * Builds two 128-bit masks from table entries of func_001FF6F0's result and passes them to func_001FEE70.
 */
#include "common.h"
struct M;
extern "C" M* func_001FF620(M, const M*);
struct M {
    unsigned long w[2];
};
struct A {
    __int128 v;
};
struct B {
    __int128 v;
};
extern M* D_00872F90;
extern "C" M* func_001FF6F0(void*, void*);
extern "C" A func_001FFF90(int);
extern "C" void func_00193BA0(B*);
extern "C" void func_001FEE70(B*, B*);
extern "C" void func_001FEF90(void* self, M a, M b) {
    A t1;
    A t2;
    B x;
    B y;
    M m1;
    M m2;
    M* g = func_001FF6F0(D_00872F90, self);
    func_00193BA0(&x);
    x.v = func_001FFF90(0).v;
    m1 = g[0];
    *(M*)&t1 = *func_001FF620(m1, &a);
    x.v = t1.v;
    func_00193BA0(&y);
    y.v = func_001FFF90(0).v;
    m2 = g[1];
    *(M*)&t2 = *func_001FF620(m2, &b);
    y.v = t2.v;
    func_001FEE70(&x, &y);
}
