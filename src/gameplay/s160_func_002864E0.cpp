#include "common.h"
struct It { int pad; s32* n; };
extern "C" s32 func_002864E0(It* a, It* b) {
    s32* x = a->n;
    if (x) { s32* y = b->n; if (y) return *x == *y; }
    return x == b->n;
}
