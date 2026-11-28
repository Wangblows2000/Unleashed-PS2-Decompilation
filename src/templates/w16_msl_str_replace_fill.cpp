// Family template: MSL-like basic_string<char>::replace(pos, n1, n2, c) (fill form; TENTATIVE identification),
// sibling of w16_msl_str_replace_range_tag (same representation, error reports D_@A0@ / D_@A1@ / D_@A2@, growth
// rule and terminators D_@A4@ / D_@A5@); the n2 copies of c are written with memset-like func_0067ECC8.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16STR_R
#define DEF_W16STR_R
struct W16RStrShort {
    u8 is_long : 1;
    u8 size : 7;
};
template <class T> struct W16RStrLongT {
    T is_long : 1;
    T cap : 31;
};
typedef W16RStrLongT<u32> W16RStrLong;
struct W16RStr {
    union {
        W16RStrLong l;
        W16RStrShort s;
        u32 w0;
    };
    u32 size;
    char* data;
};
template <class T> inline const T& w16_min(const T& a, const T& b) { return b < a ? b : a; }
struct UnkStdio16 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    void* unkC;
};
extern "C" UnkStdio16* D_0077F760[];
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560();
extern "C" void* func_0067EB10(void* d, const void* s, u32 n);
extern "C" void* func_0067EBC0(void* d, const void* s, u32 n);
inline void w16_copy_range(char* d, const char* first, const char* last) { func_0067EB10(d, first, last - first); }
struct w16_ra_tag {};
template <class It> inline int w16_distance(It a, It b, w16_ra_tag) { return b - a; }
template <class It> inline int w16_distance(It a, It b) { w16_ra_tag t; return w16_distance(a, b, t); }
void* operator new(unsigned int n);
void operator delete(void* p);
#endif
extern "C" char D_@A0@[];
extern "C" char D_@A1@[];
extern "C" char D_@A2@[];
extern "C" char D_@A4@;
extern "C" char D_@A5@;
extern "C" void* func_0067ECC8(void* d, int c, u32 n);
extern "C" W16RStr* func_@SELF@(W16RStr* self, u32 pos, u32 n1, u32 n2, char c) {
    bool is_long = self->w0 & 1;
    char* data;
    u32 cap;
    u32 sz;
    if (!is_long) {
        data = (char*)self + 1;
        cap = 11;
        sz = self->s.size;
    } else {
        data = self->data;
        cap = self->l.cap;
        sz = self->size;
    }
    if (sz < pos) {
        func_0067D008(D_0077F760[0]->unkC, D_@A0@);
        func_0067B560();
    }
    u32 rest = sz - pos;
    u32 len1 = w16_min(n1, rest);
    if (n2 > 0x7FFFFFFE || sz - len1 > 0x7FFFFFFE - n2) {
        func_0067D008(D_0077F760[0]->unkC, D_@A1@);
        func_0067B560();
    }
    u32 nsz = n2 + (sz - len1);
    u32 tail = sz - (pos + len1);
    if (nsz >= cap) {
        u32 ncap = (cap + 15) & ~15;
        while (ncap < nsz + 1) ncap = (ncap * 2 + 15) & ~15;
        char* p = (char*)operator new(ncap);
        if (!p) {
            func_0067D008(D_0077F760[0]->unkC, D_@A2@);
            func_0067B560();
        }
        if (pos) func_0067EB10(p, data, pos);
        func_0067ECC8(p + pos, (unsigned char)c, n2);
        if (tail) func_0067EB10(p + pos + n2, data + pos + len1, tail);
        p[nsz] = D_@A4@;
        if (is_long) operator delete(data);
        else self->l.is_long = 1;
        self->data = p;
        self->size = nsz;
        self->l.cap = ncap;
    } else {
        if (tail) func_0067EBC0(data + pos + n2, data + pos + len1, tail);
        func_0067ECC8(data + pos, (unsigned char)c, n2);
        data[nsz] = D_@A5@;
        if (!is_long) self->s.size = nsz;
        else self->size = nsz;
    }
    return self;
}
