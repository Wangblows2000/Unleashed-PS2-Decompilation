// Family template: if `p` is non-null, calls func_@A0@(p + @N0@, -1). Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* p, s32 v);
extern "C" void func_@SELF@(void* self, u8* p) {
    if (p) {
        func_@A0@(p + @N0@, -1);
    }
}
