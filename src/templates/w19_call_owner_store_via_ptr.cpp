// Family template: *(u8*)(*(void**)(b+@N1@)) = (u8)func_@A0@(*(void**)(self+@N0@)). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* o);
extern "C" void func_@SELF@(u8* self, u8* b) {
    *(u8*)(*(u8**)(b + @N1@)) = func_@A0@(*(void**)(self + @N0@));
}
