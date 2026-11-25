// Family template: MSL basic_string-like copy constructor (overlay copy). Short form (bit 0 of the first word
// clear): the 12-byte representation is copied as a whole; long form: zero three words, func_@A0@(this, size)
// (reserve-like), func_@A1@(this, 0, 0, data, data + size, tag) with an uninitialised empty tag object passed by
// value. Returns this. Interpretation TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10STRTAG
#define DEF_W10STRTAG
struct W10Tag {};
#endif
#ifndef DEF_W10STRREP
#define DEF_W10STRREP
struct W10StrLong {
    u32 w0;
    u32 size;
    const char* data;
};
struct W10StrShort {
    u8 buf[12];
};
union W10StrRep {
    W10StrLong l;
    W10StrShort s;
};
#endif
extern "C" void func_@A0@(void* self, u32 n);
extern "C" void func_@A1@(void* self, u32 pos, u32 n, const char* a, const char* b, W10Tag t);
extern "C" W10StrRep* func_@SELF@(W10StrRep* self, const W10StrRep* src) {
    if (!(src->l.w0 & 1)) {
        *self = *src;
    } else {
        for (u32 i = 0; i < 3; i++) {
            ((u32*)self)[i] = 0;
        }
        func_@A0@(self, src->l.size);
        W10Tag t;
        func_@A1@(self, 0, 0, src->l.data, src->l.data + src->l.size, t);
    }
    return self;
}
