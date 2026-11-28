// Family template: size() of an out-of-line string-like class: is-long predicate func_@A0@(this) ? *func_@A1@(this)
// (long size word) : func_@A2@(this) (short size, returned as u8). Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(const void* self);
extern "C" const u32* func_@A1@(const void* self);
extern "C" u8 func_@A2@(const void* self);
extern "C" u32 func_@SELF@(const void* self) {
    if (func_@A0@(self)) return *func_@A1@(self);
    return func_@A2@(self);
}
