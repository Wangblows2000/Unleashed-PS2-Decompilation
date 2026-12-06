/*
 * __ct__11CPadControlFv -- SLUS_218.46, 0x0020E920, 60 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x005027C0, 1 vtable store(s) at +0x110, 2 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct CC_CAnalysisPad {
    u8 unk0[0x110];
    CC_CAnalysisPad();
    virtual ~CC_CAnalysisPad();
};
struct CPadControl : CC_CAnalysisPad {
    u8 pad2C0[0x1AC];
    u32 unk2C0;
    u32 unk2C4;
    CPadControl();
    virtual ~CPadControl();
};
CPadControl::CPadControl() : unk2C0(0), unk2C4(0) {}
