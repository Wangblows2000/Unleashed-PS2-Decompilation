// Family template: if func_@A0@(this) is zero returns 0; otherwise stores @N1@ through the pointer member
// at offset @N0@ of `arg` and returns 1. Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self);
extern "C" s32 func_@SELF@(void* self, u8* arg) {
    if (!func_@A0@(self)) {
        return 0;
    }
    **(s32**)(arg + @N0@) = @N1@;
    return 1;
}
