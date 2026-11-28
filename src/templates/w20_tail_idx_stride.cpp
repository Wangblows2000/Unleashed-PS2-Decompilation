// Family template: tail call func_@A0@(self + i*@N0@ + @N1@).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@SELF@(u8* self, int i) {
    return func_@A0@(self + i * @N0@ + @N1@);
}
