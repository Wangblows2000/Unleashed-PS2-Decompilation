// Family template: returns *b < *c for unsigned words (a unused). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(void* a, u32* b, u32* c) {
    return *b < *c;
}
