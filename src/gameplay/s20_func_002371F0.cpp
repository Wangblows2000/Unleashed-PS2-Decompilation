#include "common.h"
struct SB { u8 f:1; u8 sz:7; };
struct Str { union { u32 a; SB b; }; u32 len; char* heap; };
extern "C" int func_002371F0(Str* s, s8 c, u32 pos) {
    char* base;
    u32 n;
    if (!(s->a & 1)) {
        base = (char*)s + 1;
        n = s->b.sz;
    } else {
        base = s->heap;
        n = s->len;
    }
    if (pos < n) {
        char* e = base + n;
        char* p = base + pos;
        for (; p < e; p++) if (c == *p) return p - base;
    }
    return -1;
}
