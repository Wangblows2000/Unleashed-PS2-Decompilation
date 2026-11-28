// Family template: if (*(void**)(self+@N0@)) { func_@A0@(*(void**)(self+@N0@), self); *(void**)(self+@N0@) = 0; }
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, void* owner);
extern "C" void func_@SELF@(u8* self) {
    void* p = *(void**)(self + @N0@);
    if (p) {
        func_@A0@(p, self);
        *(void**)(self + @N0@) = 0;
    }
}
