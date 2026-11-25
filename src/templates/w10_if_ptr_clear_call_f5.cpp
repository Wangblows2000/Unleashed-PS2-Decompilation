// Family template: if the pointer at +@N0@ is set: word at +@N1@ = 0; func_@A0@(pointer, 5.0f). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, f32 t);
extern "C" void func_@SELF@(u8* self) {
    if (*(void**)(self + @N0@)) {
        *(s32*)(self + @N1@) = 0;
        func_@A0@(*(void**)(self + @N0@), 5.0f);
    }
}
