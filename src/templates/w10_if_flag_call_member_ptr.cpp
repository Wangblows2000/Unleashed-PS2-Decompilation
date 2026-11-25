// Family template: returns func_@A0@(pointer at +@N1@) if the word at +@N0@ is set, else 0. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* p);
extern "C" s32 func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@)) return func_@A0@(*(void**)(self + @N1@));
    return 0;
}
