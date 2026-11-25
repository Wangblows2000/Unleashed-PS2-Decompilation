/*
 * __ct__10C_0084FC80Fv -- SLUS_218.46, 0x00207DD0, 68 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x00163E30, 2 vtable store(s) at +0x0, 1 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct CC_00163E30 {
    CC_00163E30();
    virtual ~CC_00163E30();
};
struct C_0084FCB0 : CC_00163E30 {
    C_0084FCB0() {}
    virtual ~C_0084FCB0();
};
struct C_0084FC80 : C_0084FCB0 {
    u8 pad5C[0x58];
    u32 unk5C;
    C_0084FC80();
    virtual ~C_0084FC80();
};
C_0084FC80::C_0084FC80() : unk5C(0) {}
