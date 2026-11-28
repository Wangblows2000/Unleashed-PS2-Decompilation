#include "common.h"
struct T { int a; int b; };
extern "C" T* D_00872CB4;
extern "C" void func_000DAB50();
extern "C" T* func_000D9530(T* t) {
    T* old = D_00872CB4;
    if (t && t->b) func_000DAB50();
    D_00872CB4 = t;
    return old;
}
