// Family template: `*dst = *src; return dst;` for a 16-byte struct of four words (word-wise copy).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4WORD4
#define DEF_W4WORD4
struct W4Word4 {
    u32 a, b, c, d;
};
#endif
extern "C" W4Word4* func_@SELF@(W4Word4* dst, const W4Word4* src) {
    *dst = *src;
    return dst;
}
