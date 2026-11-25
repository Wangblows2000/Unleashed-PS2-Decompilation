// Family template: reads a length from a two-form header (bit 0 of the first word set: length in the
// second word; clear: length in bits 7..1 of the first byte, a 7-bit bitfield) and forwards
// func_@A0@(this, 0, len, a, b, tag) with an uninitialised empty tag object passed by value. Looks like an MSL
// basic_string short/long representation (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W6STRREP
#define DEF_W6STRREP
struct W6StrShort {
    u8 is_long_flag : 1;
    u8 size : 7;
};
struct W6Tag {};
#endif
extern "C" void func_@A0@(void* self, u32 pos, u32 n, void* a, void* b, W6Tag t);
extern "C" void func_@SELF@(void* self, void* a, void* b) {
    W6Tag t;
    u32 n;
    if (*(u32*)self & 1) {
        n = *((u32*)self + 1);
    } else {
        n = ((W6StrShort*)self)->size;
    }
    func_@A0@(self, 0, n, a, b, t);
}
