#include "common.h"
struct BitSet2D4C60 { u32 a; u32 b; u32* w; };
extern "C" void func_002D4C60(BitSet2D4C60* s, u32 start, u32 n, bool v) {
    u32 end = start + n;
    u32 first = start >> 5;
    u32 last = (end - 1) >> 5;
    u32 sm = 0xFFFFFFFF << (start & 0x1F);
    u32 em = 0xFFFFFFFF;
    u32 sh = 0x20 - (end & 0x1F);
    if (sh < 0x20) em = em >> sh;
    if (first == last) {
        u32 m = sm & em;
        if (v) s->w[first] |= m;
        else s->w[first] &= ~m;
    } else if (v) {
        s->w[first] |= sm;
        for (u32 i = first + 1; i < last; i++) s->w[i] = 0xFFFFFFFF;
        s->w[last] |= em;
    } else {
        s->w[first] &= ~sm;
        for (u32 i = first + 1; i < last; i++) s->w[i] = 0;
        s->w[last] &= ~em;
    }
}
