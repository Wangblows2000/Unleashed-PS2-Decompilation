// Family template (TENTATIVE, returns f32): variant of w9_flat_dir_to_pos with both vectors copied; a = copy of
// this+@N0@, b = copy of *p; b.y = a.y = 0; return func_@A3@(func_@A2@(b, a)). Was: a = func_@A0@(this) and b = copy of the vector at this+@N0@ (constructor calls
// func_@A1@(this, src)); a.y = b.y = 0; return func_@A3@(func_@A2@(a, b)) with the vector temporary. Vector class: vptr
// C_@A0@ at +0xC. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A0@;
extern "C" void func_@A1@(C_@A0@* self, const void* src);
struct C_@A0@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A0@(const void* s) { func_@A1@(this, s); }
    C_@A0@(const C_@A0@& o);
    virtual ~C_@A0@() {}
};
extern "C" {
C_@A0@ func_@A2@(const C_@A0@& a, const C_@A0@& b);
f32 func_@A3@(const C_@A0@& v);
}
extern "C" f32 func_@SELF@(u8* self, const void* p) {
    C_@A0@ a(self + @N0@);
    C_@A0@ b(p);
    b.y = 0.0f;
    a.y = 0.0f;
    return func_@A3@(func_@A2@(b, a));
}
