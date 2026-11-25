// Family template: word at +@N0@ = 1; *(u8*)msg->unk10 = 1; returns 1. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W10MbMsg {
    u8 unk0[0x10];
    u8* unk10;
};
extern "C" s32 func_@SELF@(u8* self, W10MbMsg* msg) {
    *(s32*)(self + @N0@) = 1;
    *msg->unk10 = 1;
    return 1;
}
