// Family template: data/size getter of an out-of-line string-like class: is-long func_@A0@(this) false ->
// *d = func_@A1@(this) (short data), *n = func_@A2@(this) (short size, u8); true -> *d = *func_@A3@(this),
// *n = *func_@A4@(this). Companion of w16_str_size_dispatch_u8 / w16_str_ptr_dispatch. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(const void* self);
extern "C" void* func_@A1@(const void* self);
extern "C" u8 func_@A2@(const void* self);
extern "C" void* const* func_@A3@(const void* self);
extern "C" const u32* func_@A4@(const void* self);
extern "C" void func_@SELF@(const void* self, void** d, u32* n) {
    if (!func_@A0@(self)) {
        *d = func_@A1@(self);
        *n = func_@A2@(self);
    } else {
        *d = *func_@A3@(self);
        *n = *func_@A4@(self);
    }
}
