// Family template: as w15_key_member_vcall2_apply_n, then this->word@N5@ = this->word@N6@ = this + @N0@.
// Seed ENM_DAY 0x00929490. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15Vm2_@SELF@ { virtual void v0(); virtual void v1(); virtual void v2(u32 x); };
extern "C" u8* func_@A0@(void* k, s32 i);
extern "C" void func_@A1@(void* a, void* b, void* c);
extern "C" void* func_@A2@(s32 a, s32 b);
extern "C" void func_@SELF@(u8* s) {
    void* k = func_@A2@(1, @N2@);
    ((W15Vm2_@SELF@*)(s + @N0@))->v2(*(u32*)(func_@A0@(func_@A0@(k, 0), @N3@) + 0x14));
    func_@A1@(s + @N1@, s + @N0@, func_@A0@(k, @N4@));
    *(u8**)(s + @N5@) = s + @N0@;
    *(u8**)(s + @N6@) = s + @N0@;
}
