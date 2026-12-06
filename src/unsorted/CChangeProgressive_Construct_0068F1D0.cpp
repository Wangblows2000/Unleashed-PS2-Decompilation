/*
 * __ct__18CChangeProgressiveFv -- SLUS_218.46, 0x0068F1D0, 56 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x0068EEF0, 1 vtable store(s) at +0x1C, 1 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct CC_IChangeScreen {
    u8 unk0[0x1C];
    CC_IChangeScreen();
    virtual ~CC_IChangeScreen();
};
struct CChangeProgressive : CC_IChangeScreen {
    u8 pad94[0x74];
    u32 unk94;
    CChangeProgressive();
    virtual ~CChangeProgressive();
};
CChangeProgressive::CChangeProgressive() : unk94(0) {}
