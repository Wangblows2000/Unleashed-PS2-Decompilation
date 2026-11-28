// Family template: k = func_@A2@(1, @N2@); member@N0@.vslot2(func_@A0@(func_@A0@(k, 0), 0)->word14);
// func_@A1@(this + @N1@, this + @N0@, func_@A0@(k, 1)); func_@A3@(this + @N0@, 1, func_@A0@(k, 2)->word14, 0);
// func_@A4@(this + @N0@, 0, func_@A0@(func_@A0@(k, 2), 0)->word14, func_@A0@(func_@A0@(k, 2), 0)->word18);
// this->word@N5@ = this->word@N6@ = this + @N0@. Seed ENM_DAY 0x00928180. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15Vm2_@SELF@ { virtual void v0(); virtual void v1(); virtual void v2(u32 x); };
extern "C" u8* func_@A0@(void* k, s32 i);
extern "C" void func_@A1@(void* a, void* b, void* c);
extern "C" void* func_@A2@(s32 a, s32 b);
extern "C" void func_@A3@(void* m, s32 a, u32 b, s32 c);
extern "C" void func_@A4@(void* m, s32 a, u32 b, u32 c);
extern "C" void func_@SELF@(u8* s) {
    void* k = func_@A2@(1, @N2@);
    ((W15Vm2_@SELF@*)(s + @N0@))->v2(*(u32*)(func_@A0@(func_@A0@(k, 0), 0) + 0x14));
    func_@A1@(s + @N1@, s + @N0@, func_@A0@(k, 1));
    func_@A3@(s + @N0@, 1, *(u32*)(func_@A0@(k, 2) + 0x14), 0);
    u32 b = *(u32*)(func_@A0@(func_@A0@(k, 2), 0) + 0x18);
    func_@A4@(s + @N0@, 0, *(u32*)(func_@A0@(func_@A0@(k, 2), 0) + 0x14), b);
    *(u8**)(s + @N5@) = s + @N0@;
    *(u8**)(s + @N6@) = s + @N0@;
}
