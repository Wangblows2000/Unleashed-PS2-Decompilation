// Family template: len = func_@A0@(s) (strlen-like); then func_@A1@(this, 0, size(), s, len) where size()
// comes from a two-form header (bit 0 of the first word set: second word; clear: bits 7..1 of the first
// byte). Looks like MSL basic_string::assign(const char*) via replace (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W6STRREP2
#define DEF_W6STRREP2
struct W6StrShort2 {
    u8 is_long_flag : 1;
    u8 size : 7;
};
#endif
extern "C" u32 func_@A0@(const char* s);
extern "C" void* func_@A1@(void* self, u32 pos, u32 n, const char* s, u32 len);
extern "C" void* func_@SELF@(void* self, const char* s) {
    u32 len = func_@A0@(s);
    u32 n;
    if (*(u32*)self & 1) {
        n = *((u32*)self + 1);
    } else {
        n = ((W6StrShort2*)self)->size;
    }
    return func_@A1@(self, 0, n, s, len);
}
