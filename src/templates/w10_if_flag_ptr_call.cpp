// Family template: if the word at +@N0@ is set and the pointer at +@N1@ is non-null, func_@A0@(pointer).
// Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    if (*(u32*)(self + @N0@)) {
        void* p = *(void**)(self + @N1@);
        if (p) func_@A0@(p);
    }
}
