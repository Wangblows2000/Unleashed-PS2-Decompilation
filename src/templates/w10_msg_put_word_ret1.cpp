// Family template: *(s32*)msg->unk10 = word at +@N0@; returns 1. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W10MpMsg {
    u8 unk0[0x10];
    s32* unk10;
};
extern "C" s32 func_@SELF@(u8* self, W10MpMsg* msg) {
    *msg->unk10 = *(s32*)(self + @N0@);
    return 1;
}
