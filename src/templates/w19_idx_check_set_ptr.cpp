// Family template: if (i < *(u32*)(self+@N0@)) *(u8**)(self+@N2@) = *(u8**)(self+@N1@) + i * 4. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u32 i) {
    if (i < *(u32*)(self + @N0@)) *(u8**)(self + @N2@) = *(u8**)(self + @N1@) + i * 4;
}
