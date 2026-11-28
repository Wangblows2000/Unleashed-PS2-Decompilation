#include "common.h"
struct P32 { u16 v; u16 pad; };
static inline void cp32(P32* d, P32* s) { d->v = s->v; }
extern "C" P32* func_0034FBD0(P32* dst, P32* src, u32 n) {
    P32* r = dst;
    if (dst < src) {
        u32 i;
        P32* d;
        for (i = 0; i < n; i++) {
            d = dst;
            dst++;
            P32* sp = src;
            src++;
            d->v = sp->v;
        }
    } else if (src < dst) {
        dst += n;
        src += n;
        while (n != 0) {
            src--;
            dst--;
            cp32(dst, src);
            n--;
        }
    }
    return r;
}
