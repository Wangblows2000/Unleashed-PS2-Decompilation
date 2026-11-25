// Family template: `if (!this->+4) return 0; { C_@A1@ tmp = func_@A0@(arg, (u8*)this + 0x30); } return 1;`
// -- a temporary of a small polymorphic value class (three words, vptr at +0xC, inline destructor that only
// restores the vptr) returned through the hidden pointer and discarded. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_TMPV_@A1@
#define DEF_W12_TMPV_@A1@
class C_@A1@ {
public:
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A1@() {}
    virtual void unk_key();
};
#endif
extern "C" C_@A1@ func_@A0@(void* arg, void* p);
extern "C" s32 func_@SELF@(u8* self, void* arg) {
    if (!*(u32*)(self + 4)) return 0;
    C_@A1@ tmp = func_@A0@(arg, self + 0x30);
    return 1;
}
