// Family template (-O0): returns self + 4.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self) {
    return self + 4;
}
