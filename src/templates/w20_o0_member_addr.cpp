// Family template (-O0): returns self + @N0@.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self) {
    return self + @N0@;
}
