/*
 * func_0027F690 -- SLUS_218.46, 0x0027F690, 144 bytes. Names are placeholders; original source file unknown.
 * Same as func_0027F610 (format, then virtual slot 1 of *D_00873144) followed by an infinite loop: a fatal
 * error/panic printer. MW compiles 'for (;;) {}' to five nops and a backward branch.
 * TENTATIVE: names; va_start form as in func_0027F610.cpp.
 */
#include "common.h"
typedef char* va_list;
struct Unk27F610 {
    virtual void unk_v00();
    virtual void unk_v01(const char* text);
};
extern "C" {
extern Unk27F610* D_00873144;
s32 func_00686080(char* buf, s32 size, const char* fmt, va_list args);
}
extern "C" void func_0027F690(const char* fmt, ...) {
    char buf[0x100];
    va_list args;
    args = (va_list)__builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 : (8 - __builtin_args_info(2)) * 8);
    func_00686080(buf, sizeof(buf), fmt, args);
    D_00873144->unk_v01(buf);
    for (;;) {
    }
}
