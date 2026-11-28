/*
 * func_0048C190 -- SLUS_218.46, 0x0048C190, 88 bytes. Names are placeholders.
 * If self+0x420 is nonzero: func_000D9530(self+0x1B0); then builds a local at sp+0x20 via
 * func_001FA500(local, self+0x200, self+0x240) and func_000D9880(local, self+0x60, 0x80000000, 0, 1).
 * TENTATIVE: types of the local object and callee parameters.
 */
#include "common.h"
extern "C" void func_000D9530(void* p);
extern "C" void func_001FA500(void* a, void* b, void* c);
extern "C" void func_000D9880(void* a, void* b, u32 c, s32 d, s32 e);
extern "C" void func_0048C190(char* self) {
    if (*(s32*)(self + 0x420) != 0) {
        func_000D9530(self + 0x1B0);
        char loc[0x40];
        func_001FA500(loc, self + 0x200, self + 0x240);
        func_000D9880(loc, self + 0x60, 0x80000000u, 0, 1);
    }
}
