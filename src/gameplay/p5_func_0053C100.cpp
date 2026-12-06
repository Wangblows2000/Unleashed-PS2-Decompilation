#include "common.h"
struct Str_0053C100 {
    union {
        u32 w;
        struct { u8 big : 1; u8 sz : 7; } b;
    } h;
    u32 len;
    const char* ptr;
};
extern "C" int func_0053C100(Str_0053C100* s, char c, u32 pos) {
    const char* d;
    u32 n;
    if (!(s->h.w & 1)) {
        d = (const char*)s + 1;
        n = s->h.b.sz;
    } else {
        d = s->ptr;
        n = s->len;
    }
    if (pos < n) {
        const char* e = d + n;
        for (const char* p = d + pos; p < e; p++) {
            if (*p != c) return p - d;
        }
    }
    return -1;
}
