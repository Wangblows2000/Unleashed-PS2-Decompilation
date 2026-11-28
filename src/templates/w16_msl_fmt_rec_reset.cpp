// Family template: reset of a formatting record (TENTATIVE; MSL num_put/stream state, same layout as the
// copy-constructed record of 0x002D32A0): word 0 = -1, 64-bit +0x40 = LONG_MAX, +0x48 = 0, both strings
// (+4, +0x10) cleared through the fill-replace func_@A0@(s, 0, size(), 0, 0), 64-bit +0x20 = 0, +0x28 = 6,
// fill +0x30 = c, flags +0x32 = 0x1002, bytes +0x35/+0x34 = 0.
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
extern "C" W16FStr* func_@A0@(W16FStr* self, u32 pos, u32 n1, u32 n2, char c);
struct W16FmtRec {
    s32 w0;
    W16FStr s1;
    W16FStr s2;
    u32 pad1C;
    long l20;
    long l28;
    char fill;
    u8 pad31;
    u16 flags;
    u8 b34;
    u8 b35;
    u8 pad36[10];
    long l40;
    u32 w48;
};
inline void w16_clear_@SELF@(W16FStr* s) { func_@A0@(s, 0, s->size(), 0, 0); }
extern "C" void func_@SELF@(W16FmtRec* r, char c) {
    r->w0 = -1;
    r->l40 = 0x7FFFFFFFFFFFFFFFL;
    r->w48 = 0;
    w16_clear_@SELF@(&r->s1);
    w16_clear_@SELF@(&r->s2);
    r->l20 = 0;
    r->l28 = 6;
    r->fill = c;
    r->flags = 0x1002;
    r->b35 = 0;
    r->b34 = 0;
}
