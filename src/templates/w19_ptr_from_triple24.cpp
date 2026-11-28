// Family template: *a = (u8*)b->@N1@ + b->@N0@ * 24. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8** a, u8* b) {
    *a = *(u8**)(b + @N1@) + *(s32*)(b + @N0@) * 24;
}
