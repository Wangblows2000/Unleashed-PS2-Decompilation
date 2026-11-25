// Family template: `return func_@A0@(a) + @N0@;` -- address of a member of the object found by func_@A0@.
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* a);
extern "C" u8* func_@SELF@(void* a) {
    return func_@A0@(a) + @N0@;
}
