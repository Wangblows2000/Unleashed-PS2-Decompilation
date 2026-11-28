#include "common.h"
extern "C" int func_00192450(void*);
extern "C" void func_00178820(int, int);
extern "C" int func_001788D0(int, int);
extern "C" void func_0016E210(void*, int);
extern "C" void func_001923E0(char* self) {
    if (func_00192450(self)) {
        func_00178820(*(int*)(self + 0x37C), 0x32);
        if (func_001788D0(*(int*)(self + 0x37C), 9)) {
            func_00178820(*(int*)(self + 0x37C), 9);
            *(f32*)(self + 0x5F0) = -1.0f;
            func_0016E210(self, 1);
        }
    }
}
