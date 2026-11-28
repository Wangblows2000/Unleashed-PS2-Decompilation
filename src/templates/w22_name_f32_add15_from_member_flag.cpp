// Family template: if (!func_@A3@(this)) return 0; C_@A2@ x(this+N0) [copy ctor func_@A4@(this, src)]; x.f4 += 1.5f; func_@A1@(msg->unk10, x); return 1.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A4@(void* self, const void* src);
struct C_@A2@ {
    u32 unk0[3];
    C_@A2@(const void* s) { func_@A4@(this, s); }
    virtual ~C_@A2@() {}
    virtual void unk_v1();
};
struct W22Msg_@SELF@ { u8 unk0[0x10]; void* unk10; };
extern "C" C_@A2@ func_@A1@(void* dst, const C_@A2@& src);
extern "C" s32 func_@A3@(void* self);
extern "C" s32 func_@SELF@(u8* self, W22Msg_@SELF@* msg) {
    if (!func_@A3@(self)) return 0;
    C_@A2@ x(self + @N0@);
    *(f32*)((u8*)&x + 4) += 1.5f;
    func_@A1@(msg->unk10, x);
    return 1;
}
