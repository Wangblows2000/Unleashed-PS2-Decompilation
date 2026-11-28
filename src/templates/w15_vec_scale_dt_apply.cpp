// Family template: v = func_@A0@(this + @N0@, D_@A2@) (C_@A3@ by value; D_@A2@ is a gp-relative float, 1/60 in the seed), then func_@A1@(this + @N1@, v).
// Seed ENM_DAY 0x008EF9B0. Names UNKNOWN .
// C_@A3@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A3@(const C_@A3@& o);
    virtual ~C_@A3@() {}
};
#endif
extern "C" C_@A3@ func_@A0@(void* src, f32 t);
extern "C" void func_@A1@(void* dst, const C_@A3@& v);
extern "C" f32 D_@A2@;
extern "C" void func_@SELF@(u8* s) {
    func_@A1@(s + @N1@, func_@A0@(s + @N0@, D_@A2@));
}
