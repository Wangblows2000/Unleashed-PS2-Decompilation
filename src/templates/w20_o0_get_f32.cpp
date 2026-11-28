// Family template (-O0): returns the float at self+@N0@.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* self) {
    return *(f32*)(self + @N0@);
}
