#include "common.h"
extern "C" s32 func_002C8350(u8* a0);
extern "C" void func_002C76A0(u8* self) {
    s8 r = (s8)func_002C8350(self);
    if (r >= 2) {
        u8* p = *(u8**)self;
        *(u16*)(p + 4) = *(u16*)(p + 4) | 4;
    }
}
