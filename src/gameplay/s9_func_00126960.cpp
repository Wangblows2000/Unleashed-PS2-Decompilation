#include "common.h"
typedef char* va_list;
struct T { char pad[0x70]; void* p; char pad2[0x80-0x74]; char sub[1]; };
extern char D_0087FBD0[];
extern "C" {
s32 func_00686148(void* a, s32 fmt, va_list args);
void func_00680D18(void* a, s32 b);
}
extern "C" void func_00126960(T* t, s32 fmt, ...) {
    va_list args;
    args = (va_list)__builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 : (8 - __builtin_args_info(2)) * 8);
    func_00686148(D_0087FBD0, fmt, args);
    t->p = D_0087FBD0;
    func_00680D18(t->sub, 1);
}
