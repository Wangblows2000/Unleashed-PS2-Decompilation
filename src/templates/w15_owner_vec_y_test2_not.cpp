// Family template: o = func_00164070(); v = copy of the C_@A1@ at this + @N0@ with v.y = o->float@N1@
// (v otherwise unused); returns !func_@A0@(o, this + @N0@, o->ptr@N2@->float@N3@). Seed ENM_DAY 0x009040C0.
// Names UNKNOWN.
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
extern "C" u8* func_00164070();
extern "C" s32 func_@A0@(void* o, void* p, f32 r);
extern "C" bool func_@SELF@(u8* s) {
    u8* o = func_00164070();
    C_@A1@ v(*(C_@A1@*)(s + @N0@));
    v.y = *(f32*)(o + @N1@);
    return !func_@A0@(o, s + @N0@, *(f32*)(*(u8**)(o + @N2@) + @N3@));
}
