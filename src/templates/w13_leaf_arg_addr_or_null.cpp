// Family template: returns b + @N0@, or null when b is null (base-to-derived pointer adjustment, TENTATIVE). Real
// names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(void* self, u8* b) {
    if (!b) return 0;
    return b + @N0@;
}
