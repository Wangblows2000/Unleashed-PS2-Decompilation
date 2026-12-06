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
struct T { u8 p0[0x9F0]; u8 unk9F0[0xCA0 - 0x9F0]; u8 unkCA0[4]; };
extern "C" void func_00985C90(T* s) {
    CC_00984220 t(s->unk9F0, s->unkCA0);
}
