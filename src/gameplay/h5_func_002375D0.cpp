/*
 * func_002375D0 -- SLUS_218.46, 0x002375D0, 92 bytes. Names are placeholders.
 * x = (*a2 & 1) ? *(a2+8) : a2+1. r = func_00234FC0(*(a1+8), x). Then func_00237630(self, a1, r).
 * TENTATIVE: parameter types and names; meanings of the fields and calls.
 */
#include "common.h"
extern "C" void* func_00234FC0(void* a0, void* a1);
extern "C" void func_00237630(void* self, void* a1, void* a2);
extern "C" void func_002375D0(void* self, u8* a1, u8* a2) {
    void* x;
    if ((*(u32*)a2 & 1) != 0) {
        x = *(void**)(a2 + 8);
    } else {
        x = a2 + 1;
    }
    void* r = func_00234FC0(*(void**)(a1 + 8), x);
    func_00237630(self, a1, r);
}
