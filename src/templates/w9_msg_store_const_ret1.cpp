// Family template: message handler: *(u32*)msg->unk10 = @N0@; return 1 (this unused).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(void* self, u8* msg) {
    **(u32**)(msg + 0x10) = @N0@;
    return 1;
}
