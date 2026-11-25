// Family template: MW constructor of C_@A1@ : CC_@A0@ (base built out of line, vptr at 0); stores its vtable,
// then constructs a member at +0x60 of class C_@A2@ (three words then a vptr at +0xC; inline constructor stores
// its vtable and calls func_001F94C0(this), which clears the three words); returns this. Same member class as
// the w10_sp_new_L3_* templates. Class names are placeholders.
// SYMBOL: __ct__10C_@A1@Fv
#include "common.h"
#ifndef DEF_W13_F94C0
#define DEF_W13_F94C0
extern "C" void func_001F94C0(void* p);
struct W13MemData3 {
    u32 unk0[3];
};
#endif
struct C_@A2@ : W13MemData3 {
    C_@A2@() { func_001F94C0(this); }
    virtual ~C_@A2@();
};
struct CC_@A0@ {
    CC_@A0@();
    virtual ~CC_@A0@();
    u8 unk4[0x5C];
};
struct C_@A1@ : CC_@A0@ {
    C_@A2@ member;
    C_@A1@();
    virtual ~C_@A1@();
};
C_@A1@::C_@A1@() {}
