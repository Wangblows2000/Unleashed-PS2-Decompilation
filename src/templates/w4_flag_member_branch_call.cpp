// Family template: `if (this->m@N0@) func_@A0@(this->m@N1@); else func_@A1@(this);` Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* self);
extern "C" void func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@)) {
        func_@A0@(*(void**)(self + @N1@));
    } else {
        func_@A1@(self);
    }
}
