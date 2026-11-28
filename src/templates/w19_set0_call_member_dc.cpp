// Family template: *(s32*)(self+@N0@) = 0; tail-call func_@A0@(self+@N0@, *(self+@N1@)). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b);
extern "C" void func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = 0;
    func_@A0@(self + @N0@, *(void**)(self + @N1@));
}
