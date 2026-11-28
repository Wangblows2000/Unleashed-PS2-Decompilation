// Family template: ((u8*)*(void**)(self+@N0@))[@N1@] = (b != 0). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 b) {
    (*(u8**)(self + @N0@))[@N1@] = (b != 0);
}
