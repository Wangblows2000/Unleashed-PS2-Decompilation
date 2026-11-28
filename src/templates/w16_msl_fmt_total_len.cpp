// Family template: total length of a formatting description (TENTATIVE; MSL num_put/stream helper): start
// with the string at +0x28; for each of count (+4) 0x50-byte records (data +8; record layout as in
// w16_msl_fmt_rec_reset) add the first string's size, take max(total, (u32)width +0x20) by reference when the
// record's word 0 is -2, add the second string's size. 64-bit loop index. Returns the total.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16_TL
#define DEF_W16_TL
struct W16TLShort {
    u8 is_long : 1;
    u8 size : 7;
};
struct W16TLStr {
    union {
        W16TLShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    u32 size() const { return (w0 & 1) ? size_ : s.size; }
};
struct W16TLStr2 {
    union {
        W16TLShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    bool is_long() const { return (w0 & 1) != 0; }
    u32 size() const { return !is_long() ? s.size : size_; }
};
struct W16TLRec {
    s32 w0;
    W16TLStr2 s1;
    W16TLStr2 s2;
    u32 pad1C;
    long l20;
    long l28;
    u8 pad30[0x10];
    long l40;
    u32 w48;
    u32 pad4C;
};
template <class T> inline const T& w16_max(const T& a, const T& b) { return a < b ? b : a; }
#endif
struct W16TLObj_@SELF@ {
    u32 unk0;
    u32 count;
    W16TLRec* data;
    u8 pad[0x1C];
    W16TLStr str;
};
extern "C" u32 func_@SELF@(W16TLObj_@SELF@* o) {
    u32 total = o->str.size();
    for (unsigned long i = 0; i < o->count; i++) {
        W16TLRec& e = o->data[i];
        total += e.s1.size();
        if (e.w0 == -2) {
            u32 w = e.l20;
            total = w16_max(total, w);
        }
        total += e.s2.size();
    }
    return total;
}
