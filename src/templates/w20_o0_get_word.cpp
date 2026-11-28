// Family template (-O0): returns the word at self+@N0@.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u8* self) {
    return *(u32*)(self + @N0@);
}
