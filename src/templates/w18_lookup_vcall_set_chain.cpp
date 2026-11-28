// Family template: four steps driven by a lookup table argument `a` (func_@A0@(obj, idx) returns a record whose
// word at +0x14 is used): sub-object at +@N0@ virtual slot 2 (vptr at +0), func_@A1@(this+@N1@, this+@N0@, rec),
// func_@A2@(this+@N2@, this+@N0@, rec2->w14) and sub-object at +@N3@ virtual slot 2. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct L_@SELF@ { u8 p[0x14]; s32 w14; };
struct V_@SELF@ { virtual void v0(); virtual void v1(); virtual void v2(s32); u8 d[0x10]; };
struct S_@SELF@ { u8 p0[@N0@]; V_@SELF@ o0; u8 p1[@N3@ - @N0@ - 0x14]; V_@SELF@ o3; };
extern "C" L_@SELF@* func_@A0@(void*, s32);
extern "C" void func_@A1@(void*, void*, s32);
extern "C" void func_@A2@(void*, void*, s32);
extern "C" void func_@SELF@(S_@SELF@* s, void* a) {
    s->o0.v2(func_@A0@(func_@A0@(a, 0), 1)->w14);
    func_@A1@((u8*)s + @N1@, &s->o0, (s32)func_@A0@(a, 1));
    func_@A2@((u8*)s + @N2@, &s->o0, func_@A0@(func_@A0@(a, 2), 0x23)->w14);
    s->o3.v2(func_@A0@(func_@A0@(a, 0), 2)->w14);
}
