/*
 * __ct__10C_00856A50Fv -- SLUS_218.46, 0x003C41C0, 88 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x00163E30, 3 vtable store(s) at +0x0, 3 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct CC_00163E30 {
    CC_00163E30();
    virtual ~CC_00163E30();
};
struct C_0084B4B0 : CC_00163E30 {
    C_0084B4B0() {}
    virtual ~C_0084B4B0();
};
struct C_0084BD20 : C_0084B4B0 {
    u8 pad60[0x5C];
    s64 unk60;
    C_0084BD20() : unk60(0) {}
    virtual ~C_0084BD20();
};
struct C_00856A50 : C_0084BD20 {
    u32 unk68;
    u8 unk6C;
    C_00856A50();
    virtual ~C_00856A50();
};
C_00856A50::C_00856A50() : unk68(0), unk6C(0) {}
