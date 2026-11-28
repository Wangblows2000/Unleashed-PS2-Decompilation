// Family template: return the upper seven bits of the byte at *func_@A0@() (bit-field). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Bits_@SELF@ { u8 lo : 1; u8 hi : 7; };
extern "C" W19Bits_@SELF@* func_@A0@(void);
extern "C" u32 func_@SELF@(void) {
    return func_@A0@()->hi;
}
