// Family template: returns whether func_@A0@(*b) is non-zero (first argument unused). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@A0@(u32 a);
extern "C" bool func_@SELF@(void* self, u32* b) {
    return func_@A0@(*b) != 0;
}
