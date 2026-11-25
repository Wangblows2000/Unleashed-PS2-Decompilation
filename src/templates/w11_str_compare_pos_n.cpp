// Family template: MSL-like basic_string::compare(pos, n1, s, n2) with exceptions disabled (TENTATIVE): two-form
// representation (bit 0 of word 0 set: size word 1, data word 2; clear: size in bits 7..1 of byte 0, data
// inline at +1); pos > size reports through func_@A0@(D_@A1@[0]->unkC, D_@A2@) (fprintf-like to stderr) and
// func_@A3@() (abort-like); then func_@A4@(data + pos, s, min(rlen, n2)) (char_traits::compare-like).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W11STR
#define DEF_W11STR
struct W11StrShort {
    u8 is_long_flag : 1;
    u8 size : 7;
};
struct W11Str {
    u32 w0;
    u32 size;
    char* data;
};
template <class T> inline const T& w11_min(const T& a, const T& b) { return b < a ? b : a; }
#endif
struct UnkStdio_@A1@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    void* unkC;
};
extern "C" UnkStdio_@A1@* D_@A1@[];
extern "C" char D_@A2@[];
extern "C" void func_@A0@(void* f, const char* s);
extern "C" void func_@A3@();
extern "C" int func_@A4@(const char* a, const char* b, u32 n);
extern "C" int func_@SELF@(const W11Str* self, u32 pos, u32 n1, const char* s, u32 n2) {
    const char* data;
    u32 sz;
    if (!(self->w0 & 1)) {
        data = (const char*)self + 1;
        sz = ((const W11StrShort*)self)->size;
    } else {
        data = self->data;
        sz = self->size;
    }
    if (sz < pos) {
        func_@A0@(D_@A1@[0]->unkC, D_@A2@);
        func_@A3@();
    }
    u32 rlen = w11_min(sz - pos, n1);
    int result = func_@A4@(data + pos, s, w11_min(rlen, n2));
    if (result == 0) {
        if (rlen < n2) return -1;
        return rlen != n2;
    }
    return result;
}
