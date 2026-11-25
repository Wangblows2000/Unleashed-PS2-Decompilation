/*
 * __ct__10C_0084BC00Fv -- SLUS_218.46, 0x00175220, 92 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x00163E30, 4 vtable store(s) at +0x0, 1 zeroed member(s).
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
struct C_0084B470 : C_0084B4B0 {
    C_0084B470() {}
    virtual ~C_0084B470();
};
struct C_0084BC80 : C_0084B470 {
    u8 pad5C[0x58];
    u32 unk5C;
    C_0084BC80() : unk5C(0) {}
    virtual ~C_0084BC80();
};
struct C_0084BC00 : C_0084BC80 {
    C_0084BC00();
    virtual ~C_0084BC00();
};
C_0084BC00::C_0084BC00() {}
