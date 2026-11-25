/*
 * func_0027F610 -- SLUS_218.46, 0x0027F610, 128 bytes. Names are placeholders; original source file unknown.
 * printf-style function: formats into a 256-byte stack buffer with func_00686080 (vsnprintf-like) and passes
 * the text to virtual slot 1 (vtable +0xC) of the object pointed to by the $gp global D_00873144.
 * MW EABI va_start is reproduced with __builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 :
 * (8 - __builtin_args_info(2)) * 8); the original MSL stdarg macro text is UNKNOWN (this form is register- and
 * byte-proven only). TENTATIVE: names.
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
extern "C" void func_0027F610(const char* fmt, ...) {
    char buf[0x100];
    va_list args;
    args = (va_list)__builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 : (8 - __builtin_args_info(2)) * 8);
    func_00686080(buf, sizeof(buf), fmt, args);
    D_00873144->unk_v01(buf);
}
