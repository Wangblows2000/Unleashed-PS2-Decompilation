// Family template: tail virtual call of slot 1 (vtable +0xC) on the embedded object at offset @N0@
// (its vptr at +0). Class unknown; declared with two virtuals so the call goes through $t9.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W6VS1
#define DEF_W6VS1
struct W6VSlot1 {
    virtual void unk_v0();
    virtual void unk_v1();
};
#endif
extern "C" void func_@SELF@(u8* self) {
    ((W6VSlot1*)(self + @N0@))->unk_v1();
}
