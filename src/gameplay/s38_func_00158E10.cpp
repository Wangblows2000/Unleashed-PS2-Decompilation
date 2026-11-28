#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" void func_00118F30(void* a);
extern "C" void func_00118F20(void* a);
extern "C" void func_00116C00(void* a, void* b, s32 c);
extern "C" s32 func_0011A500(void* a, s32 b);
extern "C" void func_00119B80(void* a, s32 b);
extern "C" void func_00116E00(void* a, s32 b);
extern "C" void func_00116CB0(void* a, s32 b);
extern "C" void func_00116BF0(void* a);
extern "C" s32 func_0011AD00(void* a, s32 b, s32 c, s32 d);
extern "C" void func_00119AE0(void* a, s32 b);
extern "C" char D_007ACAD8[];
extern "C" s32 func_00158E10(void* a, s32 x, s32 flag) {
    s32 s0 = func_00119AD0(a);
    func_00118F30(a);
    func_00116C00(a, D_007ACAD8, -1);
    if (func_0011A500(a, -2) >= 0) {
        func_00119B80(a, -2);
        func_00118F20(a);
        func_00116E00(a, x);
        if (flag) func_00116CB0(a, 1);
        else func_00116BF0(a);
        if (func_0011AD00(a, 3, 1, 0) >= 0) {
            func_00119B80(a, -2);
            return 0;
        }
    }
    func_00119AE0(a, s0);
    return 0;
}
