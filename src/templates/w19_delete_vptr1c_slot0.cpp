// Family template: `if (self) self->unk_v0(1)` (deleting destructor, vptr at +0x1C). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19D_@SELF@ {
    u32 unk[7];
    virtual void unk_v0(s32 flags);
};
extern "C" void func_@SELF@(W19D_@SELF@* self) {
    if (self) self->unk_v0(1);
}
