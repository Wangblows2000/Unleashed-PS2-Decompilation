// Family template: returns i >= 0 && i < @N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(void* self, s32 i) {
    if (i >= 0) {
        if (i < @N0@) return 1;
    }
    return 0;
}
