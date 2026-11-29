#include "common.h"
extern "C" void func_001192E0(void* o, s32 i, s32* out);
extern "C" s32 func_00119AD0(void* o);
extern "C" void func_00119270(void* o, s32 i, s32* out);
extern "C" void func_00119030(void* o, s32 i);
extern "C" s32 func_00159120(void* o, s32 a, s32 b);
extern "C" s32 func_0011AD00(void* o, s32 a, s32 b, s32 c);
extern "C" void func_00119B80(void* o, s32 i);
extern "C" void func_00119B60(void* o, s32 i);
static inline s32 inner(void* o) {
    s32 b;
    s32 a = 0;
    func_001192E0(o, 2, &b);
    if (func_00119AD0(o) >= 3) func_00119270(o, 3, &a);
    func_00119030(o, 1);
    if (func_00159120(o, b, a) >= 0) {
        func_00119030(o, -2);
        if (func_0011AD00(o, 1, 1, 1) >= 0) {
            func_00119B80(o, -2);
            return 1;
        }
        func_00119B60(o, 1);
    }
    return -1;
}
extern "C" s32 func_00159420(void* o) {
    if (inner(o) >= 0) return 1;
    return -1;
}
