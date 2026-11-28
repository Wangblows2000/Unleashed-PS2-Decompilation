/*
 * func_002AFD00 -- SLUS_218.46, 0x002AFD00, 72 bytes. Calls func_002AFE00(&it, self, &key); returns *(it+0x14)
 * unless it == self+4, then 0. TENTATIVE: types of key and it.
 */
#include "common.h"
extern "C" void func_002AFE00(void* out, void* self, void* key);
extern "C" s32 func_002AFD00(void* self, void* key) {
    void* it;
    func_002AFE00(&it, self, &key);
    if (it != (u8*)self + 4) {
        return *(s32*)((u8*)it + 0x14);
    }
    return 0;
}
