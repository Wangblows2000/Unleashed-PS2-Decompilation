#include "common.h"
struct T { s32 a; s32 b; };
extern "C" void func_002A7100(T* t, s32 f);
extern "C" void func_000D6BF0(void* p);
inline void dt(T* t) { if (t) { func_002A7100(t, 0); } }
struct H { T* p; ~H() { if (p) { dt(p); func_000D6BF0(p); } } };
extern "C" void func_002A6940(T** pp, T* n) {
    H h;
    h.p = *pp;
    *pp = n;
}
