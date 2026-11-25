/*
 * __ct__10C_00854F30Fv -- SLUS_218.46, 0x00364370, 80 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x00163E30, 3 vtable store(s) at +0x0, 1 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct CC_00163E30 {
    CC_00163E30();
    virtual ~CC_00163E30();
};
struct C_0084AC40 : CC_00163E30 {
    C_0084AC40() {}
    virtual ~C_0084AC40();
};
struct C_0084AC70 : C_0084AC40 {
    C_0084AC70() {}
    virtual ~C_0084AC70();
};
struct C_00854F30 : C_0084AC70 {
    u8 pad5C[0x58];
    u32 unk5C;
    C_00854F30();
    virtual ~C_00854F30();
};
C_00854F30::C_00854F30() : unk5C(0) {}
