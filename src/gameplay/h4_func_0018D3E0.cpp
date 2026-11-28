/*
 * func_0018D3E0 -- SLUS_218.46, 0x0018D3E0, 64 bytes. Names are placeholders.
 * Calls func_0017ACA0 on self+0xD0; if the result is nonnull calls func_0015EEA0 on it with
 * the second argument and flag 1.
 * TENTATIVE: parameter types; meanings of callee arguments.
 */
#include "common.h"
extern "C" void* func_0017ACA0(void* a);
extern "C" void func_0015EEA0(void* a, void* b, s32 flag);
extern "C" void func_0018D3E0(u8* self, void* b) {
    void* p = func_0017ACA0(*(void**)(self + 0xD0));
    if (p != 0) {
        func_0015EEA0(p, b, 1);
    }
}
