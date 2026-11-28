/*
 * func_00286E50 -- SLUS_218.46, 0x00286E50, 60 bytes. Names are placeholders.
 * r = func_00286FA0(self); if r < 0 returns 0; else calls func_00286CF0(self, r) and returns 1.
 * TENTATIVE: parameter types and return types of the callees.
 */
#include "common.h"
extern "C" s32 func_00286FA0(void* self);
extern "C" void func_00286CF0(void* self, s32 r);
extern "C" s32 func_00286E50(void* self) {
    s32 r = func_00286FA0(self);
    if (r >= 0) {
        func_00286CF0(self, r);
        return 1;
    }
    return 0;
}
