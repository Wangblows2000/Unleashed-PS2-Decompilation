// Family template: accessor of an out-of-line string-like class: is-long predicate func_@A0@(this) ? *func_@A1@(this)
// (long word) : func_@A2@(this) (short form, returned directly; data() by position). Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(const void* self);
extern "C" void* const* func_@A1@(const void* self);
extern "C" void* func_@A2@(const void* self);
extern "C" void* func_@SELF@(const void* self) {
    if (func_@A0@(self)) return *func_@A1@(self);
    return func_@A2@(self);
}
