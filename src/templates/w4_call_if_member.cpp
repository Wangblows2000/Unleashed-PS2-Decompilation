// Family template: `if (this->m) func_@A0@(this->m);` for a pointer member at this+@N0@ (accessed by
// byte offset because the class layout is unknown). Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    void* p = *(void**)(self + @N0@);
    if (p) {
        func_@A0@(p);
    }
}
