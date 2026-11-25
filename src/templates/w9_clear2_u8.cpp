// Family template: clear the bytes at offsets @N0@ and @N1@ of `this`.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    self[@N0@] = 0;
    self[@N1@] = 0;
}
