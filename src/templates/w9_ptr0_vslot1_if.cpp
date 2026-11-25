// Family template: if the pointer at offset 0 of `this` is non-null, call its virtual slot 1 (vtable +0xC); not a
// tail call. Class unknown; declared with two virtuals so the call goes through $t9.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W9VS1
#define DEF_W9VS1
struct W9VSlot1 {
    virtual void unk_v0();
    virtual void unk_v1();
};
#endif
extern "C" void func_@SELF@(W9VSlot1** self) {
    if (*self) {
        (*self)->unk_v1();
    }
}
