// Family template: `if (func_@A0@(self)) return func_@A1@(self); return 0;`. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self);
extern "C" s32 func_@A1@(void* self);
extern "C" s32 func_@SELF@(void* self) {
    if (func_@A0@(self)) return func_@A1@(self);
    return 0;
}
