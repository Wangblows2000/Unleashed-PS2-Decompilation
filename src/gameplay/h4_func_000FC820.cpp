/*
 * func_000FC820 -- SLUS_218.46, 0x000FC820, 72 bytes. Names are placeholders.
 * Increments counter D_00872D6C; lazily allocates object at D_00872D68.
 * TENTATIVE: types and names of globals; meaning of the allocation.
 */
#include "common.h"
extern "C" void* D_00872D68;
extern "C" s32 D_00872D6C;
extern "C" void* func_000D6BD0(s32 size);
extern "C" void* func_000FC8B0(void* p);
extern "C" void* func_000FC820(void) {
    D_00872D6C = D_00872D6C + 1;
    if (D_00872D68 == 0) {
        void* p = func_000D6BD0(0x20);
        if (p != 0) {
            p = func_000FC8B0(p);
        }
        D_00872D68 = p;
    }
    return D_00872D68;
}
