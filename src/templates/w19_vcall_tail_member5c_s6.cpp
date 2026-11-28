// Family template: tail virtual call (slot 6) on the object stored at +0x5C: `self->unk5C->unk_v6()`. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19T_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
};
struct W19S_@SELF@ {
    u8 unk[0x5C];
    W19T_@SELF@* unk5C;
};
extern "C" void func_@SELF@(W19S_@SELF@* self) {
    self->unk5C->unk_v6();
}
