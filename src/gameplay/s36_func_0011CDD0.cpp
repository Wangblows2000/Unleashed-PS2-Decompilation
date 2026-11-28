#include "common.h"
extern "C" s32 func_00119AD0(void*);
extern "C" void func_001192E0(void*, s32, void*);
extern "C" s32 func_00119400(void*, s32);
extern "C" s32 func_0011C770(void*, s32, s32, char*, s32);
extern "C" char D_007AAE40[];
extern "C" s32 func_0011CDD0(void* self) {
    s32 n = func_00119AD0(self);
    s32 x = 0;
    char* y = D_007AAE40;
    func_001192E0(self, 2, &x);
    s32 z = func_00119400(self, 2);
    if (n > 2) func_001192E0(self, 3, &y);
    s32 r = func_0011C770(self, x, z, y, 0);
    if (r >= 0) return 1;
    return -1;
}
