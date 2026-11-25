// Family template: returns D_@A0@[this->word at +@N0@] from a table of s16. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s16 D_@A0@[];
extern "C" s16 func_@SELF@(u8* self) {
    return D_@A0@[*(s32*)(self + @N0@)];
}
