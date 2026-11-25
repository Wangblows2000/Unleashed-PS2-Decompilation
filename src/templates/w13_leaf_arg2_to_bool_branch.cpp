// Family template: returns 1 when the second argument is non-zero, else 0 (branch form). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(void* self, void* b) {
    if (!b) return 0;
    return 1;
}
