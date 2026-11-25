// Family template: returns the first float of entry [this->m@N0@] of the 16-byte-stride table D_@A0@.
// Table contents and names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W6TAB16
#define DEF_W6TAB16
struct W6Tab16 {
    f32 v0;
    u8 unk4[0xC];
};
#endif
extern W6Tab16 D_@A0@[];
extern "C" f32 func_@SELF@(u8* self) {
    return D_@A0@[*(s32*)(self + @N0@)].v0;
}
