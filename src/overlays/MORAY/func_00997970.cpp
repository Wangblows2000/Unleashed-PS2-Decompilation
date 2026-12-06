#include "common.h"
struct CVector_MORAY {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual void v0();
    ~CVector_MORAY() {}
};
struct CC_00984220 : CVector_MORAY {
    CC_00984220(void* a, void* b);
};
struct U { u8 p0[0x10]; void* unk10; s32 unk14; };
struct T { u8 p0[0x1D0]; u8 unk1D0[0x10]; s32 unk1E0; };
extern "C" s32 func_00997970(T* s, U* u) {
    if (u->unk14) s->unk1E0 = 3;
    else s->unk1E0 = 1;
    CC_00984220 t(s->unk1D0, u->unk10);
    return 1;
}
