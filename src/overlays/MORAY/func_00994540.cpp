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
struct T { u8 p0[0x600]; u8 unk600[0x58]; s32 unk658; u8 p1[4]; s32 unk660; s32 unk664; };
extern "C" s32 func_00994540(T* s, void* x) {
    if (!s->unk660) return 0;
    if (!s->unk658) return 0;
    {
        CC_00984220 t(x, s->unk600);
    }
    s->unk660 = 0;
    s->unk664 = 1;
    return 1;
}
