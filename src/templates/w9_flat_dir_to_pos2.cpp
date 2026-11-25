// Family template (TENTATIVE, returns f32; b.y cleared before a.y): a = func_@A0@(this) and b = copy of the vector at this+@N0@ (constructor calls
// func_@A2@(this, src)); a.y = b.y = 0; return func_@A4@(func_@A3@(a, b)) with the vector temporary. Vector class: vptr
// C_@A1@ at +0xC. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A1@;
extern "C" void func_@A2@(C_@A1@* self, const void* src);
struct C_@A1@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A1@(const void* s) { func_@A2@(this, s); }
    C_@A1@(const C_@A1@& o);
    virtual ~C_@A1@() {}
};
extern "C" {
C_@A1@ func_@A0@(void* self);
C_@A1@ func_@A3@(const C_@A1@& a, const C_@A1@& b);
f32 func_@A4@(const C_@A1@& v);
}
extern "C" f32 func_@SELF@(u8* self) {
    C_@A1@ a = func_@A0@(self);
    C_@A1@ b(self + @N0@);
    b.y = 0.0f;
    a.y = 0.0f;
    return func_@A4@(func_@A3@(a, b));
}
