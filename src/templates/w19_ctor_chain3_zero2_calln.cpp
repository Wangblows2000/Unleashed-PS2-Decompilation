// Family template: constructor of C_@A0@ (class chain as in w19_sp_new_chain3_zero2: out-of-line base constructor
// CC_@A1@ of size 0x60, inline constructors of C_@A2@ and C_@A3@ (zeroes the 64-bit value at +0x60) and C_@A0@),
// whose body calls func_@A4@(this, @N0@); returns this. Names and fields UNKNOWN.
// SYMBOL: __ct__10C_@A0@Fv
#include "common.h"
struct UnkObjBase {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~UnkObjBase();
};
struct CC_@A1@ : UnkObjBase {
    u8 unk[0x60 - 4];
    CC_@A1@();
};
struct C_@A2@ : CC_@A1@ {
    C_@A2@() {}
    virtual ~C_@A2@();
};
struct C_@A3@ : C_@A2@ {
    long unk60;
    C_@A3@() : unk60(0) {}
    virtual ~C_@A3@();
};
struct C_@A0@;
extern "C" void func_@A4@(C_@A0@* self, s32 v);
struct C_@A0@ : C_@A3@ {
    C_@A0@();
    virtual ~C_@A0@();
};
C_@A0@::C_@A0@() { func_@A4@(this, @N0@); }
