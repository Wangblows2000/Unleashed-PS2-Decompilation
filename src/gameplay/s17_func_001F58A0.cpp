#include "common.h"
typedef char* va_list;
extern char D_00880440[];
extern "C" {
s32 func_00686148(void* a, s32 fmt, va_list args);
void func_00680420(void* a);
}
extern "C" void func_001F58A0(s32 a, s32 fmt, ...) {
    va_list args;
    args = (va_list)__builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 : (8 - __builtin_args_info(2)) * 8);
    func_00686148(D_00880440, fmt, args);
    func_00680420(D_00880440);
}
