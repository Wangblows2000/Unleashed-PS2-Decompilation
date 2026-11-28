// Family template: k = func_@A2@(1, @N2@); this->member@N0@.vslot2(func_@A0@(func_@A0@(k, 0), @N3@)->word14);
// func_@A4@(this + @N7@) (vector result discarded); func_@A1@(this + @N1@, this + @N0@, func_@A0@(k, @N4@));
// func_@A3@(this, k); this->word@N5@ = this->word@N6@ = this + @N0@. Seed ENM_DAY 0x008EBF90. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A5@
#define DEF_C_@A5@
struct C_@A5@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A5@(const C_@A5@& o);
    virtual ~C_@A5@() {}
};
#endif
// C_@A5@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
struct W15Vm2_@SELF@ { virtual void v0(); virtual void v1(); virtual void v2(u32 x); };
extern "C" u8* func_@A0@(void* k, s32 i);
extern "C" void func_@A1@(void* a, void* b, void* c);
extern "C" void* func_@A2@(s32 a, s32 b);
extern "C" void func_@A3@(void* s, void* k);
extern "C" C_@A5@ func_@A4@(void* m);
extern "C" void func_@SELF@(u8* s) {
    void* k = func_@A2@(1, @N2@);
    ((W15Vm2_@SELF@*)(s + @N0@))->v2(*(u32*)(func_@A0@(func_@A0@(k, 0), @N3@) + 0x14));
    func_@A4@(s + @N7@);
    func_@A1@(s + @N1@, s + @N0@, func_@A0@(k, @N4@));
    func_@A3@(s, k);
    *(u8**)(s + @N5@) = s + @N0@;
    *(u8**)(s + @N6@) = s + @N0@;
}
