// Family template: MSL-like parser helper skipping white space (TENTATIVE): while first != last and the
// isspace-like func_@A0@(*first) is true, ++first; returns first through a hidden pointer. The iterators
// are one-pointer structs without a copy constructor, passed by value in registers (narrowed at
// each use); the result type has a constructor.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16_PIT
#define DEF_W16_PIT
struct W16PIt {
    const char* p;
};
struct W16PItR {
    const char* p;
    W16PItR(const char* q) : p(q) {}
};
#endif
extern "C" int func_@A0@(int c);
struct W16PObj_@SELF@;
extern "C" W16PItR func_@SELF@(W16PObj_@SELF@* self, W16PIt first, W16PIt last) {
    while (first.p != last.p && func_@A0@(*first.p)) ++first.p;
    return W16PItR(first.p);
}
