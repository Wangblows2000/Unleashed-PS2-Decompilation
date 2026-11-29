#include "common.h"
struct T { s32 a; s32 b; };
extern "C" void func_002A7170(T* t, s32 b);
extern "C" void func_000D6BF0(void* p);
inline void dt(T* t) { if (t) { if (t->b) func_002A7170(t, t->b); } }
struct H { T* p; ~H() { if (p) { dt(p); func_000D6BF0(p); } } };
extern "C" void func_002A6830(T** pp, T* n) {
    H h;
    h.p = *pp;
    *pp = n;
}
