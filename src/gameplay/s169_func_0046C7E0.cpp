#include "common.h"
struct S { char pad[0x2D]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; };
extern "C" u8 D_00897ED0[];
extern "C" void FadeAdaptor_vfunc01(void*);
inline bool test(S* s) {
    if (s->b2 || s->b1) return true;
    return false;
}
extern "C" void func_0046C7E0(S* s) {
    if (test(s)) FadeAdaptor_vfunc01(D_00897ED0);
}
