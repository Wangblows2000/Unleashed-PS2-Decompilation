#include "common.h"
extern "C" void func_001FC080(void* a, void* b);
extern "C" void func_000FEA60(void** p);
extern "C" void func_00200FE0(u8* s1, void* s0) {
    void* local = *(void**)(s1 + 0x10);
    while (local != (void*)(s1 + 8)) {
        void* node = *(void**)((u8*)local + 0x10);
        func_001FC080(node, s0);
        func_000FEA60(&local);
    }
}
