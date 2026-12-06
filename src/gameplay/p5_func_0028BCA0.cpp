#include "common.h"
struct N0028BCA0 {
    char* a;
    char* b;
};
struct R0028BCA0 { R0028BCA0(){} R0028BCA0(const R0028BCA0& o):v(o.v){}
    s32 v;
};
extern "C" R0028BCA0 func_0028B990(s32 a1, s32 a2, char* n, f32 x, f32 y);
extern "C" R0028BCA0 func_0028BCA0(s32 a1, s32 a2, N0028BCA0* t) {
    if (!t->b) {
        return *(R0028BCA0*)(t->a + 4);
    }
    return func_0028B990(a1, a2, t->b, *(f32*)(t->a + 4), *(f32*)(t->b + 8));
}
