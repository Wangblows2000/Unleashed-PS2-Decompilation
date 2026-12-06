#include "common.h"
struct BV { u32 a; u32 nbits; u32* w; };
struct It { u32* p; u32 off; };
extern "C" void func_002D4E90(BV* v, It pos, u32 n) {
    u32 mask = ~0u << (pos.off & 31);
    u32 ws = n >> 5;
    u32 end = v->nbits + n;
    u32 top = ((end - 1) >> 5) + 1;
    u32 lo = (pos.off >> 5) + ws;
    if (ws) {
        for (u32 i = top - 1; i >= lo; i--) v->w[i] = v->w[i - ws];
    }
    u32 s = n & 31;
    u32 rs = 32 - s;
    for (u32 i = top - 1; i > lo; i--) {
        v->w[i] <<= s;
        v->w[i] |= v->w[i - 1] >> rs;
    }
    if (ws || mask == ~0u) {
        v->w[lo] <<= s;
    } else {
        u32 old = v->w[lo];
        v->w[lo] = old << s;
        v->w[lo] &= mask;
        v->w[lo] |= ~mask & old;
    }
}
