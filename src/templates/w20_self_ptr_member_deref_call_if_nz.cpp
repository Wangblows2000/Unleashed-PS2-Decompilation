// Family template: p = *(self->@N0@); if (p) func_@A0@(p);
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    void* p = **(void***)(self + @N0@);
    if (p) func_@A0@(p);
}
