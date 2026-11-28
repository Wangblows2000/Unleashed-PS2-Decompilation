// Family template: if (*(u32*)(this+N0)) { func_@A0@(msg->unk10, this+N1); return 1; } return 0. C_@A1@ is the 16-byte name-like class.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A1@ {
    u32 unk0[3];
    virtual ~C_@A1@() {}
    virtual void unk_v1();
};
struct W22Msg_@SELF@ { u8 unk0[0x10]; void* unk10; };
extern "C" C_@A1@ func_@A0@(void* dst, const C_@A1@& src);
extern "C" s32 func_@SELF@(u8* self, W22Msg_@SELF@* msg) {
    if (*(u32*)(self + @N0@)) {
        func_@A0@(msg->unk10, *(C_@A1@*)(self + @N1@));
        return 1;
    }
    return 0;
}
