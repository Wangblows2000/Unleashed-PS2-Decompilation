#include "common.h"
struct M { unsigned long w[2]; };
struct A { unsigned long w[2]; } __attribute__((aligned(16)));
extern M* D_00872F90;
extern "C" M* func_001FF6F0(void*);
extern "C" A* func_001FF5E0(A*, M*);
extern "C" void func_001FF6B0(A*);
extern "C" void func_001FF250(M* p) {
    A x; *(M*)&x = *p;
    M* g = func_001FF6F0(D_00872F90);
    A y = x;
    M z = *g;
    func_001FF5E0(&y, &z);
    func_001FF6B0(&y);
}
