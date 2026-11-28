/*
 * func_000FC870 -- SLUS_218.46, 0x000FC870, 64 bytes. Names are placeholders.
 * Decrements counter D_00872D6C; on reaching zero releases object at D_00872D68.
 * TENTATIVE: types and names of globals; meaning of func_000FC930 flag.
 */
#include "common.h"
extern "C" void* D_00872D68;
extern "C" s32 D_00872D6C;
extern "C" void func_000FC930(void* p, s32 flag);
extern "C" void func_000FC870(void) {
    D_00872D6C = D_00872D6C - 1;
    if (D_00872D6C == 0) {
        if (D_00872D68 != 0) {
            func_000FC930(D_00872D68, 1);
            D_00872D68 = 0;
        }
        D_00872D6C = 0;
    }
}
