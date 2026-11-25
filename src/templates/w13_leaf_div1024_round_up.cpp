// Family template: returns (b + 0x3FF) / 1024 (signed division by a power of two; first argument unused). Real
// names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(void* self, s32 b) {
    return (b + 0x3FF) / 1024;
}
