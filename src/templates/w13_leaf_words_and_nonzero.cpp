// Family template: returns whether (word at +@N0@) & (word at +@N1@) is non-zero. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return (*(u32*)(self + @N0@) & *(u32*)(self + @N1@)) != 0;
}
