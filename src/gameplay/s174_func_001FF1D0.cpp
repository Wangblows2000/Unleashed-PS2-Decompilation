#include "common.h"
struct V { u64 a, b; };
struct E { V a; V b; };
extern "C" void* D_00872F90;
extern "C" E* func_001FF6F0(void* m, int id);
extern "C" void func_001FF5E0(V* a, V* b);
extern "C" int func_001FF6B0(V* a);
extern "C" int func_001FF1D0(int a, int b) {
    E* p = func_001FF6F0(D_00872F90, a);
    E* q = func_001FF6F0(D_00872F90, b);
    V y = p->b;
    V x = q->a;
    func_001FF5E0(&x, &y);
    return func_001FF6B0(&x);
}
