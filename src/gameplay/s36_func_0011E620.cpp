#include "common.h"
extern "C" s32 func_0014D300(void*, s32, s32, s32);
extern "C" s32 func_00119AD0(void*);
extern "C" void func_00119030(void*, s32);
extern "C" void func_00118F20(void*);
extern "C" void func_001576B0(void*, s32);
extern "C" s32 func_0011AD00(void*, s32, s32, s32);
extern "C" void func_00135B70(void*, const char*);
extern "C" void func_00119170(void*, s32, s32);
extern "C" void func_00119AE0(void*, s32);
extern "C" char D_007AB060[];
extern "C" s32 func_0011E620(void* self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    if (a4 < 0) return func_0014D300(self, a2, a3, a5);
    s32 saved = func_00119AD0(self);
    func_00119030(self, a4);
    func_00118F20(self);
    func_001576B0(self, a2);
    func_001576B0(self, a3);
    if (func_0011AD00(self, 3, 1, 0) < 0) {
        func_00135B70(self, D_007AB060);
        return 0;
    }
    func_00119170(self, -1, a5);
    func_00119AE0(self, saved);
    return 1;
}
