#include "common.h"
struct CVector_GAIA_2ND {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual void v0();
    ~CVector_GAIA_2ND() {}
};
struct CC_009853F0 : CVector_GAIA_2ND {
    CC_009853F0(void* a, void* b);
};
struct G { u8 p0[0x3A90]; u8 unk3A90[4]; };
extern "C" G* D_00874480;
extern "C" void func_0099BFC0(void* s) {
    CC_009853F0 t(D_00874480->unk3A90, s);
}
