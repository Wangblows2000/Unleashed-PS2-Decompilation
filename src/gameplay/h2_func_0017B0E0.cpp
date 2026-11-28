#include "common.h"
extern "C" void* func_0016C030(void* a);
extern "C" void func_0018D4D0(void* v, void* p, void* q, u8 r);
extern "C" void func_0017B0E0(void* a, u8* b) {
    void* s0 = *(void**)b;
    void* v = func_0016C030(a);
    func_0018D4D0(v, b + 0x10, s0, b[0x18]);
}
