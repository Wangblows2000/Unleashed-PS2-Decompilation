#include "common.h"
extern "C" u64* func_001FF660(u64* p, u64 m) {
    unsigned i = 0;
    goto test;
body:
    p[i] = ~p[i];
    i++;
test:
    if (i < 2) goto body;
    if (m) p[1] &= m;
    return p;
}
