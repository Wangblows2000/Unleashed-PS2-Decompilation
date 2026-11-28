// Family template: MSL-like basic_string<char> forwarding member (TENTATIVE: append(first, last) = replace(size(), 0, first, last)):
// tail-calls func_@A0@(this, size(), 0, first, last). size() reads the two-form representation (bit 0 of word 0 set: size
// word 1; clear: bits 7..1 of byte 0).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16STR_FWD
#define DEF_W16STR_FWD
struct W16FStrShort {
    u8 is_long : 1;
    u8 size : 7;
};
struct W16FStr {
    union {
        W16FStrShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    u32 size() const { return (w0 & 1) ? size_ : s.size; }
};
#endif
extern "C" W16FStr* func_@A0@(W16FStr* self, u32 pos, u32 n, const char* first, const char* last);
extern "C" W16FStr* func_@SELF@(W16FStr* self, const char* first, const char* last) {
    return func_@A0@(self, self->size(), 0, first, last);
}
