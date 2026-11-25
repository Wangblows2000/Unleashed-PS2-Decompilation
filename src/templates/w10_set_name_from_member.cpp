// Family template: message handler that passes the name-like member at +@N0@ (converted through the 16-byte class
// C_@A1@: 3 words, vptr at +0xC, constructor from const char* = func_001F9760) to func_@A0@(msg->unk10, name).
// func_@A0@ returns a C_@A1@ by value (discarded; inline destructor only restores the vptr). Returns 1.
// Roles TENTATIVE (layout from the code).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_001F9760(void* self, const void* src);
struct C_@A1@ {
    u32 unk0[3];
    C_@A1@(const char* s) { func_001F9760(this, s); }
    virtual ~C_@A1@() {}
    virtual void unk_v1();
};
struct W10SnMsg_@SELF@ {
    u8 unk0[0x10];
    void* unk10;
};
struct W10SnObj_@SELF@ {
    u8 unk0[@N0@];
    char name[16];
};
extern "C" C_@A1@ func_@A0@(void* dst, const C_@A1@& src);
extern "C" s32 func_@SELF@(W10SnObj_@SELF@* self, W10SnMsg_@SELF@* msg) {
    func_@A0@(msg->unk10, self->name);
    return 1;
}
