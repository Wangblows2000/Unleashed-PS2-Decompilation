#include "common.h"
struct X_001508F0 { u32 f0; u32 f4; };
extern "C" int func_0014D300(void*, X_001508F0*, X_001508F0*, int*);
extern "C" int func_001508F0(void* self, X_001508F0* a, X_001508F0* b, bool* out) {
    if (a->f0 == b->f0) {
        *out = a->f4 == b->f4;
    } else if ((a->f0 & 0x4000000) && (b->f0 & 0x4000000)) {
        int v;
        if (!func_0014D300(self, a, b, &v)) return 0;
        *out = v == 0;
    } else {
        *out = false;
    }
    return 1;
}
