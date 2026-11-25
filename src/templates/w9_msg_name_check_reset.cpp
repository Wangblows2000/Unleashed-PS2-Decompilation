// Family template (TENTATIVE): message handler returning 0: if func_@A0@(msg + 0x10, D_@A1@) is zero: if msg->unk0 !=
// func_@A2@(this + 0x20) then this->unk@N0@ = 0; otherwise if func_@A0@(msg + 0x10, D_@A3@) is zero then
// this->unk@N1@ = 0. D_@A1@/D_@A3@ look like strings, func_@A0@ a compare. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
extern const char D_@A1@[];
extern const char D_@A3@[];
s32 func_@A0@(void* s, const char* t);
u32 func_@A2@(void* p);
}
extern "C" s32 func_@SELF@(u8* self, u32* msg) {
    if (!func_@A0@(msg + 4, D_@A1@)) {
        if (msg[0] != func_@A2@(self + 0x20)) {
            *(u32*)(self + @N0@) = 0;
        }
    } else if (!func_@A0@(msg + 4, D_@A3@)) {
        *(u32*)(self + @N1@) = 0;
    }
    return 0;
}
