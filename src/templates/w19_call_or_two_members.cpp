// Family template: if (func_@A0@(self)) { if (member@N0@ != 0) { if (member@N1@ != 0) return 0; } } return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(u8* self);
extern "C" s32 func_@SELF@(u8* self) {
    if (func_@A0@(self)) {
        if (*(s32*)(self + @N0@) != 0) {
            if (*(s32*)(self + @N1@) != 0) return 0;
        }
    }
    return 1;
}
