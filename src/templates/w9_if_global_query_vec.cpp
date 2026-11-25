// Family template (TENTATIVE): if the global word D_@A0@ is zero return -1; otherwise copy the vector at this+@N0@
// into a local (class with vptr C_@A1@ at +0xC whose constructor calls func_@A2@(this, src)) and return
// func_@A3@(arg, &v, 0, 0, 0.0f). Names UNKNOWN.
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
    return func_@A3@(arg, &v, 0, 0, 0.0f);
}
