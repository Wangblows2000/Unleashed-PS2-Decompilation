/*
 * func_0015EB30 -- SLUS_218.46, 0x0015EB30, 92 bytes. Names are placeholders.
 * If b == 0 returns 0. r = func_0015EB90(self); if r == b returns 0; else func_0015EEA0(self, r->0x34, 0) and returns 1.
 * TENTATIVE: parameter types; meaning of the callees.
 */
#include "common.h"
extern "C" void* func_0015EB90(void* self);
extern "C" void func_0015EEA0(void* a, void* b, s32 c);
extern "C" s32 func_0015EB30(void* self, void* b) {
    if (b != 0) {
        u8* r = (u8*)func_0015EB90(self);
        if ((void*)r != b) {
            func_0015EEA0(self, *(void**)(r + 0x34), 0);
            return 1;
        }
    }
    return 0;
}
