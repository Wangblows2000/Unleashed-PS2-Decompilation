// Family template (TENTATIVE): message handler: if !func_@A0@(this) or !unk@N0@ or !unk@N1@: msg->unk10 = 0, return 0;
// otherwise msg->unk10 = (!unk@N2@ || func_@A1@(this, unk@N3@ as f32)) ? 3 : 1, return 1. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self);
extern "C" s32 func_@A1@(void* self, f32 t);
extern "C" s32 func_@SELF@(u8* self, u8* msg) {
    if (!func_@A0@(self) || !*(u32*)(self + @N0@) || !*(u32*)(self + @N1@)) {
        *(u32*)(msg + 0x10) = 0;
        return 0;
    }
    if (!*(u32*)(self + @N2@) || func_@A1@(self, *(f32*)(self + @N3@))) {
        *(u32*)(msg + 0x10) = 3;
        return 1;
    }
    *(u32*)(msg + 0x10) = 1;
    return 1;
}
