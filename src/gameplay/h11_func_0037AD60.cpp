#include "common.h"
extern "C" s32 func_0038A820(s32 a);
extern "C" void func_002C5C30(void* a, s32 b, s32 c, s32 d);
extern "C" void func_0037AD60(void* unused, void* self) {
    if (func_0038A820(0) != 0) {
        func_002C5C30(self, 16, 1, 0);
    } else {
        func_002C5C30(self, 0, 0, 0);
    }
}
