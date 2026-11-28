// Family template: if slot i of the word array at +@N0@ is in use (not -1), marks it free (-1) and decrements
// the use count at +@N1@. Hand-written from ENM_DAY 0x00930720; roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 i) {
    s32* p = &((s32*)(self + @N0@))[i];
    if (*p != -1) {
        *p = -1;
        *(s32*)(self + @N1@) -= 1;
    }
}
