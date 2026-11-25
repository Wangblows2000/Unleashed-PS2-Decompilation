// Family template: sets bit (b + word at +@N0@) in *c. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 b, u32* c) {
    *c |= 1 << (b + *(s32*)(self + @N0@));
}
