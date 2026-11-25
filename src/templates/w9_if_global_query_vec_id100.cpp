// Family template (TENTATIVE): as w9_if_global_query_vec, but the last argument is 100.0f when arg == @N1@, else 0.0f:
// if D_@A0@ is zero return -1; v = copy of the vector at this+@N0@; return func_@A3@(arg, &v, 0, 0, t). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A1@;
extern "C" void func_@A2@(C_@A1@* self, const void* src);
struct C_@A1@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A1@(const void* s) { func_@A2@(this, s); }
    virtual ~C_@A1@() {}
};
extern "C" {
extern u32 D_@A0@;
s32 func_@A3@(void* a, C_@A1@* v, s32 b, s32 c, f32 t);
}
extern "C" s32 func_@SELF@(u8* self, void* arg) {
    if (!D_@A0@) {
        return -1;
    }
    C_@A1@ v(self + @N0@);
    f32 t = 0.0f;
    if ((s32)arg == @N1@) {
        t = 100.0f;
    }
    return func_@A3@(arg, &v, 0, 0, t);
}
