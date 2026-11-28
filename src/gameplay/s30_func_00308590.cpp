#include "common.h"
typedef char* va_list;
extern char D_00885FE0[];
extern "C" {
s32 func_00686148(void* a, s32 fmt, va_list args);
void func_000DCC90(void* a, void* b);
void func_0034EF70(void* a, void* b);
void func_000D2760(void* a, s32 b);
}
struct O { char b[16]; };
extern "C" void func_00308590(s32 a, s32 fmt, ...) {
    va_list args;
    O y;
    O x;
    args = (va_list)__builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 : (8 - __builtin_args_info(2)) * 8);
    func_00686148(D_00885FE0, fmt, args);
    func_000DCC90(&x, D_00885FE0);
    func_0034EF70(&y, &x);
    func_000D2760(&x, -1);
    func_000D2760(&y, -1);
}
