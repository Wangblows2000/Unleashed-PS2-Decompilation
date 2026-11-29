#include "common.h"
struct It { f32* p; };
static inline void iswap(It x, It y) { f32 t = *x.p; *x.p = *y.p; *y.p = t; }
extern "C" void func_0022DFB0(It a, It b, It c) {
    bool t0 = !(*c.p < *a.p);
    bool t1 = !(*b.p < *c.p);
    if (t0 && t1) return;
    if (!t0 && !t1) { iswap(a, b); return; }
    if (*b.p < *a.p) iswap(a, b);
    if (t0) iswap(b, c); else iswap(a, c);
}
