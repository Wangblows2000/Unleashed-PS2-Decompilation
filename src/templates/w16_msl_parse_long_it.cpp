// Family template: MSL-like parser helper reading a decimal long (64-bit; TENTATIVE): *out = 0; while it != last and
// the isdigit-like func_@A0@(*it) is true, *out = *out * 10 + (*it++ - '0'); returns it through a hidden pointer;
// first/last are
// iterators with a user copy constructor (passed by address). The iterators
// are one-pointer structs without a copy constructor, passed by value in registers (narrowed at
// each use); the result type has a constructor.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16_PIT
#define DEF_W16_PIT
struct W16PIt {
    const char* p;
};
struct W16PItC {
    const char* p;
    W16PItC(const W16PItC& o) : p(o.p) {}
};
struct W16PItR {
    const char* p;
    W16PItR(const char* q) : p(q) {}
};
#endif
extern "C" int func_@A0@(int c);
struct W16PObj_@SELF@;
extern "C" W16PItR func_@SELF@(const W16PItC& first, const W16PItC& last, long* out) {
    *out = 0;
    W16PIt it;
    it.p = first.p;
    while (it.p != last.p && func_@A0@(*it.p)) {
        char c = *it.p++;
        *out = *out * 10;
        *out += c - '0';
    }
    return W16PItR(it.p);
}
