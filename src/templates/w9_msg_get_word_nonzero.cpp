// Family template: message handler: v = this->unk@N0@; if v == 0 return 0; msg->unk10 = v; return 1.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, u8* msg) {
    u32 v = *(u32*)(self + @N0@);
    if (v) {
        *(u32*)(msg + 0x10) = v;
        return 1;
    }
    return 0;
}
