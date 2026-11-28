#include "common.h"
extern "C" void func_003D85E0(void* a);
extern "C" void func_000DA190(void* a);
extern "C" void func_003D7B40(void* a);
extern "C" void func_003C4DF0(char* self) {
    for (int i = 0; i < 3; i++) {
        func_003D85E0(self + i * 16 + 0x25C);
        func_000DA190(self + i * 24 + 0x210);
        func_003D7B40(self + i * 32 + 0x1AC);
    }
    *(int*)(self + 0x20C) = 0;
    *(int*)(self + 0x258) = 0;
}
