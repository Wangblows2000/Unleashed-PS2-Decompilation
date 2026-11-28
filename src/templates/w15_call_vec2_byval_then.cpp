// Family template: func_@A0@(this, copy of vector +@N0@, copy of vector +@N1@, 0, 0, f, 1.0f) (C_@A2@
// arguments by value), then func_@A1@(this, 1). Seed ENM_DAY 0x00921B10. Names UNKNOWN.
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
    C_@A2@() {}
    C_@A2@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_@A2@(const C_@A2@& o) { func_@A3@(this, &o); }
    virtual ~C_@A2@() {}
};
#endif
// C_@A2@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy); inline
// constructors call func_@A3@ (copy) as free functions so the class name can vary.
extern "C" void func_@A0@(void* s, C_@A2@ a, C_@A2@ b, s32 c, s32 d, f32 f, f32 g);
extern "C" void func_@A1@(void* s, s32 a);
extern "C" void func_@SELF@(u8* s, f32 f) {
    func_@A0@(s, *(C_@A2@*)(s + @N0@), *(C_@A2@*)(s + @N1@), 0, 0, f, 1.0f);
    func_@A1@(s, 1);
}
