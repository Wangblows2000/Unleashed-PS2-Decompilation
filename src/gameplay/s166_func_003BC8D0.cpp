#include "common.h"
struct R { s32 cap; s32 r; s32 w; u8 full; };
extern "C" s32 func_003BC8D0(R* q) {
    s32 w = q->w;
    s32 r = q->r;
    if (w > r) return w - r;
    if (r > w) return w + (q->cap - r);
    if (q->full && r == w) return w + (q->cap - r);
    return 0;
}
