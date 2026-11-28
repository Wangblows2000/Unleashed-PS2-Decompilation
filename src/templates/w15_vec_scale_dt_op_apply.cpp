// Family template: t = func_@A0@(this + @N0@, D_@A3@) (gp-relative float, 1/60 in the seed); u = func_@A1@(this + @N1@, t) (C_@A4@ by value);
// func_@A2@(this, u). Seed ENM_DAY 0x008E2CB0. Names UNKNOWN.
// C_@A4@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A4@(const C_@A4@& o);
    virtual ~C_@A4@() {}
};
#endif
extern "C" C_@A4@ func_@A0@(void* src, f32 t);
extern "C" C_@A4@ func_@A1@(void* p, const C_@A4@& v);
extern "C" void func_@A2@(void* s, const C_@A4@& v);
extern "C" f32 D_@A3@;
extern "C" void func_@SELF@(u8* s) {
    func_@A2@(s, func_@A1@(s + @N1@, func_@A0@(s + @N0@, D_@A3@)));
}
