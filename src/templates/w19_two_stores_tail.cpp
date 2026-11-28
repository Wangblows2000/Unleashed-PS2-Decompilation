// Family template: *(s32*)(self+@N0@) = b; *(s32*)(b+@N1@) = self; return func_@A0@(*(s32*)(self+@N0@)). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32 p);
extern "C" void func_@SELF@(u8* self, u8* b) {
    *(u8**)(self + @N0@) = b;
    *(u8**)(b + @N1@) = self;
    func_@A0@(*(s32*)(self + @N0@));
}
