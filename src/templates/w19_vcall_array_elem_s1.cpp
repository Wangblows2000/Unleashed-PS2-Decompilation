// Family template: p = self[a]; if (p) p->slot1() with p's vptr at +@N0@ (vtable offset 0xC). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vi_@SELF@ {
    u8 pad[@N0@];
    virtual void unk_v0();
    virtual void unk_v1();
};
extern "C" void func_@SELF@(W19Vi_@SELF@** self, s32 a) {
    W19Vi_@SELF@* p = self[a];
    if (p) p->unk_v1();
}
