// Family template: o = func_00164070(); v = copy of the C_@A2@ at this + @N0@ (inline copy ctor: vptr,
// then func_001F9760); v.y = o->float@N1@; returns !func_@A0@(o, &v, D_@A1@) (D_@A1@ a gp-relative float).
// Seed ENM_DAY 0x008FCB60. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A2@_FN
#define DEF_C_@A2@_FN
struct C_@A2@;
extern "C" void func_@A3@(C_@A2@* d, const C_@A2@* s);
struct C_@A2@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A2@(const C_@A2@& o) { func_@A3@(this, &o); }
    virtual ~C_@A2@() {}
};
#endif
// C_@A2@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy); inline
// constructors call func_@A3@ (copy) as free functions so the class name can vary.
extern "C" u8* func_00164070();
extern "C" s32 func_@A0@(void* o, C_@A2@* v, f32 r);
extern "C" f32 D_@A1@;
extern "C" bool func_@SELF@(u8* s) {
    u8* o = func_00164070();
    C_@A2@ v(*(C_@A2@*)(s + @N0@));
    v.y = *(f32*)(o + @N1@);
    return !func_@A0@(o, &v, D_@A1@);
}
