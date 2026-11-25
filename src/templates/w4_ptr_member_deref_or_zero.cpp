// Family template: `return this->m@N0@ ? *this->m@N0@ : 0;` (32-bit value behind a pointer member).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(const u8* self) {
    const s32* p = *(s32* const*)(self + @N0@);
    if (p) {
        return *p;
    }
    return 0;
}
