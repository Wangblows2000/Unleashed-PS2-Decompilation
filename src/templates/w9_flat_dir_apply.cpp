// Family template (TENTATIVE): a = vector at this+@N0@, b = vector at this+@N1@, c = vector at *tgt (copies via
// constructor calling func_@A2@); c.y = b.y = 0; d = func_@A3@(c, b); func_@A5@(&d, func_@A4@(d)) (assign, result
// discarded); d.y = a.y = 0; return func_@A6@(&a, &d) (f32). Vector class: vptr C_@A1@ at +0xC. Names UNKNOWN.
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
C_@A1@ func_@A3@(const C_@A1@& a, const C_@A1@& b);
C_@A1@ func_@A4@(const C_@A1@& v);
C_@A1@ func_@A5@(C_@A1@* dst, const C_@A1@& v);
f32 func_@A6@(C_@A1@* a, C_@A1@* b);
}
extern "C" f32 func_@SELF@(u8* self, void* tgt) {
    C_@A1@ a(self + @N0@);
    C_@A1@ b(self + @N1@);
    C_@A1@ c(tgt);
    c.y = 0.0f;
    b.y = 0.0f;
    C_@A1@ d = func_@A3@(c, b);
    func_@A5@(&d, func_@A4@(d));
    d.y = 0.0f;
    a.y = 0.0f;
    return func_@A6@(&a, &d);
}
