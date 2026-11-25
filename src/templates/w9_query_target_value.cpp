// Family template (TENTATIVE): if func_@A0@(this) and this->unk@N0@ and this->unk@N1@ are all non-zero:
// out->unk14 = this->unk@N2@, return 1; otherwise out->unk14 = 0, return 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self);
extern "C" s32 func_@SELF@(u8* self, u8* out) {
    if (!func_@A0@(self) || !*(u32*)(self + @N0@) || !*(u32*)(self + @N1@)) {
        *(u32*)(out + 0x14) = 0;
        return 0;
    }
    *(u32*)(out + 0x14) = *(u32*)(self + @N2@);
    return 1;
}
