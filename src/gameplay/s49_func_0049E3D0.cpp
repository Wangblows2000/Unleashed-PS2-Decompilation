#include "common.h"
extern "C" int func_001DB1A0();
extern "C" void func_004A0150(char*, int);
extern "C" void func_0049E3D0(char* self) {
    if (*(u8*)(self + 0x12C0)) {
        if (!func_001DB1A0()) { func_004A0150(self, 0); *(u8*)(self + 0x12C1) = 1; }
    } else {
        if (func_001DB1A0()) { func_004A0150(self, 1); *(u8*)(self + 0x12C1) = 0; }
    }
}
