// Family template: returns the first word of entry this->unk@N0@ of the 16-byte-stride table D_@A0@.
// SYMBOL: func_@SELF@
#include "common.h"
struct W10Tab16 {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wC;
};
extern "C" W10Tab16 D_@A0@[];
extern "C" u32 func_@SELF@(u8* self) {
    return D_@A0@[*(s32*)(self + @N0@)].w0;
}
