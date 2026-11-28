// Family template: a = copy of the vector at +@N0@ of *D_@A0@, b = copy of this + @N1@ (inline copy ctors);
// d = func_@A1@(a, b); f = func_@A3@(func_@A2@(this + @N2@)) (forward of the rotation matrix); returns
// (360/65536) * (u16)((s32)(10430.378f * atan2(-d.z, d.x)) - (s32)(10430.378f * atan2(-f.z, f.x))) with
// atan2 = func_@A4@. Seed ENM_DAY 0x008D09E0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A5@_CTF
#define DEF_C_@A5@_CTF
struct C_@A5@;
extern "C" void func_@A6@(C_@A5@* d, const C_@A5@* s);
struct C_@A5@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A5@(const C_@A5@& o) { func_@A6@(this, &o); }
    virtual ~C_@A5@() {}
};
#endif
// C_@A5@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy); its inline copy
// constructor sets the vptr and calls func_@A6@ (written as a free function so the class name can vary).
struct W15M_@SELF@ { f32 m[16]; };
extern "C" u8* D_@A0@;
extern "C" C_@A5@ func_@A1@(const C_@A5@& a, const C_@A5@& b);
extern "C" W15M_@SELF@ func_@A2@(void* q);
extern "C" C_@A5@ func_@A3@(const W15M_@SELF@& m);
extern "C" f32 func_@A4@(f32 y, f32 x);
extern "C" f32 func_@SELF@(u8* s) {
    C_@A5@ a(*(C_@A5@*)(D_@A0@ + @N0@));
    C_@A5@ b(*(C_@A5@*)(s + @N1@));
    C_@A5@ d = func_@A1@(a, b);
    C_@A5@ f = func_@A3@(func_@A2@(s + @N2@));
    s32 t = (s32)(10430.378f * func_@A4@(-d.z, d.x));
    return 0.0054931640625f * (f32)(s32)(u16)(t - (s32)(10430.378f * func_@A4@(-f.z, f.x)));
}
