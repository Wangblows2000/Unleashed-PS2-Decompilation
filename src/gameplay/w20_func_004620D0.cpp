// lazy create global object
// Names unknown.
#include "common.h"
extern "C" void* func_000D6BD0(unsigned n);
extern "C" void* func_00462160(void* p);
extern void* D_0087376C;
extern "C" void func_004620D0() {
    if (!D_0087376C) {
        void* p = func_000D6BD0(0xB4);
        if (p) p = func_00462160(p);
        D_0087376C = p;
    }
}
