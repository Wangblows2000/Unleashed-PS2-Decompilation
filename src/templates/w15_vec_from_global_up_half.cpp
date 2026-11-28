// Family template: returns (by value, hidden pointer) a C_@A1@ copied from the vector at +@N0@ of *D_@A0@
// with y raised by 0.5. Seed ENM_DAY 0x0091AAB0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A1@_FN
#define DEF_C_@A1@_FN
struct C_@A1@;
extern "C" void func_@A2@(C_@A1@* d, const C_@A1@* s);
struct C_@A1@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A1@(const C_@A1@& o) { func_@A2@(this, &o); }
    virtual ~C_@A1@() {}
};
#endif
// C_@A1@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy); inline
// constructors call func_@A2@ (copy) as free functions so the class name can vary.
extern "C" u8* D_@A0@;
extern "C" C_@A1@ func_@SELF@() {
    C_@A1@ v(*(C_@A1@*)(D_@A0@ + @N0@));
    v.y += 0.5f;
    return v;
}
