// Family template: return the f32 at offset @N1@ of the object pointed to by the word at offset @N0@ of `this`.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* self) {
    return *(f32*)(*(u8**)(self + @N0@) + @N1@);
}
