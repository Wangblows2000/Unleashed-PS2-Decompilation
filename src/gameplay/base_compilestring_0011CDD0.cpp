#include "common.h"
extern "C" s32 func_00119AD0(void*);
extern "C" void sq_getstring(void*, s32, void*);
extern "C" s32 sq_getsize(void*, s32);
extern "C" s32 sq_compile_Wrapper(void*, s32, s32, char*, s32);
extern "C" char D_007AAE40[];
extern "C" s32 base_compilestring(void* self) {
    s32 n = func_00119AD0(self);
    s32 x = 0;
    char* y = D_007AAE40;
    sq_getstring(self, 2, &x);
    s32 z = sq_getsize(self, 2);
    if (n > 2) sq_getstring(self, 3, &y);
    s32 r = sq_compile_Wrapper(self, x, z, y, 0);
    if (r >= 0) return 1;
    return -1;
}
/* base_compilestring was func_0011CDD0 (address 0x0011CDD0); evidence: analysis/naming/names.csv */
