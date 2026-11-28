/*
 * func_00183ED0 -- SLUS_218.46, 0x00183ED0, 64 bytes. Names are placeholders.
 * Calls func_001FA490 on self+0x1B0 with a1, then on self+0x1F0 with a2.
 * TENTATIVE: parameter types; meaning of the func_001FA490 arguments.
 */
#include "common.h"
extern "C" void func_001FA490(void* obj, void* arg);
extern "C" void func_00183ED0(void* self, void* a1, void* a2) {
    func_001FA490((u8*)self + 0x1B0, a1);
    func_001FA490((u8*)self + 0x1F0, a2);
}
