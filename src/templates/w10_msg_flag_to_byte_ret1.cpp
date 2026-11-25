// Family template: *(u8*)msg->unk10 = (word at +@N0@ == 0); returns 1. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W10MfMsg {
    u8 unk0[0x10];
    u8* unk10;
};
extern "C" s32 func_@SELF@(u8* self, W10MfMsg* msg) {
    if (*(s32*)(self + @N0@)) {
        *msg->unk10 = 0;
    } else {
        *msg->unk10 = 1;
    }
    return 1;
}
