#include "common.h"
extern "C" s32 func_0014D300(void*, s32, s32, s32);
extern "C" s32 func_00119AD0(void*);
extern "C" void func_00119030(void*, s32);
extern "C" void func_00118F20(void*);
extern "C" void SQVM_Push(void*, s32);
extern "C" s32 sq_call(void*, s32, s32, s32);
extern "C" void func_00135B70(void*, const char*);
extern "C" void sq_getinteger(void*, s32, s32);
extern "C" void sq_settop(void*, s32);
extern "C" char D_007AB060[];
extern "C" s32 _sort_compare(void* self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    if (a4 < 0) return func_0014D300(self, a2, a3, a5);
    s32 saved = func_00119AD0(self);
    func_00119030(self, a4);
    func_00118F20(self);
    SQVM_Push(self, a2);
    SQVM_Push(self, a3);
    if (sq_call(self, 3, 1, 0) < 0) {
        func_00135B70(self, D_007AB060);
        return 0;
    }
    sq_getinteger(self, -1, a5);
    sq_settop(self, saved);
    return 1;
}
/* _sort_compare was func_0011E620 (address 0x0011E620); evidence: analysis/naming/names.csv */
