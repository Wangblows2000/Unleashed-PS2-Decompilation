#include "common.h"
extern "C" void* Heap_Alloc(s32 n, s32 f);
extern "C" void func_0067ECC8(void* p, s32 v, s32 n);
extern "C" void* func_000D6690(s32 a, s32 b) {
    s32 n = a * b;
    void* p = Heap_Alloc(n, 0);
    func_0067ECC8(p, 0, n);
    return p;
}
