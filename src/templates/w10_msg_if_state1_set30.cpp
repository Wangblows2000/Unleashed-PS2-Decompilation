// Family template: message query: if the word at +@N0@ equals 1, *(s32*)msg->unk10 = 30 and return 1; else 0.
// Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W10MsMsg {
    u8 unk0[0x10];
    s32* unk10;
};
extern "C" s32 func_@SELF@(u8* self, W10MsMsg* msg) {
    if (*(s32*)(self + @N0@) == 1) {
        *msg->unk10 = 30;
        return 1;
    }
    return 0;
}
