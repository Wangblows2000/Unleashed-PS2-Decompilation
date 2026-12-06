/*
 * __ct__15CChangePAL_NTSCFv -- SLUS_218.46, 0x006904B0, 56 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x0068EEF0, 1 vtable store(s) at +0x1C, 1 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct CC_IChangeScreen {
    u8 unk0[0x1C];
    CC_IChangeScreen();
    virtual ~CC_IChangeScreen();
};
struct CChangePAL_NTSC : CC_IChangeScreen {
    u8 pad94[0x74];
    u32 unk94;
    CChangePAL_NTSC();
    virtual ~CChangePAL_NTSC();
};
CChangePAL_NTSC::CChangePAL_NTSC() : unk94(0) {}
