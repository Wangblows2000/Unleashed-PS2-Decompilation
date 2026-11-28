// Family template: returns (*a != *b) as (a==b)^1 for word pointers. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(s32* a, s32* b) {
    return (*a == *b) ^ 1;
}
