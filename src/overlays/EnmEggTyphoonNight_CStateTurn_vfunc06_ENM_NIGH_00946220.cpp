#include "common.h"
extern "C" char* func_00164070();
extern "C" void func_00943280(char* p, s32 a, s32 b, s32 c);
extern "C" void EnmEggTyphoonNight_CStateTurn_vfunc06_ENM_NIGH() {
    char* p = func_00164070();
    func_00943280(p, 0x3EAE, 1, *(s32*)(p + 0xC80));
    *(s32*)(p + 0xC80) = -1;
}
