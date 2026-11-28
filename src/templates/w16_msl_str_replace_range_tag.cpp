// Family template: MSL-like basic_string<char>::replace(pos, n1, first, last) with exceptions disabled
// (TENTATIVE identification; structure read from the code). Two-form representation (bit 0 of word 0 set: long
// form {capacity in bits 31..1 of word 0, size word 1, data word 2}; clear: size in bits 7..1 of byte 0, data
// inline at +1, capacity 11). Errors report through func_0067D008(D_0077F760[0]->unkC, message) (fprintf-like
// to stderr) and func_0067B560() (abort-like): pos > size (D_@A0@), result too long (D_@A1@), allocation failure
// (D_@A2@). Reallocating path: capacity grows by (c * 2 + 15) & ~15 from (old + 15) & ~15 until it holds
// size + 1; memcpy-like func_0067EB10 copies the three pieces. In-place path: a temporary string (zeroed, then
// filled by func_@A3@(&tmp, first, last, 0)) is used when [first, last) lies in the moved tail; memmove-like
// func_0067EBC0. Terminators are stored from small-data chars D_@A4@ / D_@A5@ (charT() constants).
// The trailing iterator-category tag parameter is passed by value (callers load an uninitialised byte into
// $t1); declaring it gives the original stack layout (n1 home at sp+0xD8). Needed forms: the long-form
// flag/capacity bitfields in a class template (W16RStrLongT<u32>: MW keeps lw/sw for template-typed bitfields,
// narrows plain 1-bit stores to lbu/sb); n2 through a tag-dispatch distance() with a named tag local (else MW
// reuses n2 for the memcpy length); the temporary's data pointer through `W16RStr* tp`, short case first;
// `if (!is_long) short size = n; else size = n;`.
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
extern "C" void func_@A3@(W16RStr* s, const char* first, const char* last, u32 tag);
extern "C" W16RStr* func_@SELF@(W16RStr* self, u32 pos, u32 n1, const char* first, const char* last, w16_ra_tag) {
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
    u32 n2 = w16_distance(first, last);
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
        w16_copy_range(p + pos, first, last);
        if (tail) func_0067EB10(p + pos + n2, data + pos + len1, tail);
        p[nsz] = D_@A4@;
        if (is_long) operator delete(data);
        else self->l.is_long = 1;
        self->data = p;
        self->size = nsz;
        self->l.cap = ncap;
    } else {
        W16RStr tmp;
        u32* w = (u32*)&tmp;
        for (u32 i = 0; i < 3; i++) w[i] = 0;
        if (tail && data + pos + n2 < last && last <= data + sz) {
            func_@A3@(&tmp, first, last, 0);
            W16RStr* tp = &tmp;
            if (!(tp->w0 & 1)) first = (char*)tp + 1;
            else first = tp->data;
        }
        if (tail) func_0067EBC0(data + pos + n2, data + pos + len1, tail);
        func_0067EBC0(data + pos, first, n2);
        data[nsz] = D_@A5@;
        if (!is_long) self->s.size = nsz;
        else self->size = nsz;
        if (tmp.w0 & 1) operator delete(tmp.data);
    }
    return self;
}
