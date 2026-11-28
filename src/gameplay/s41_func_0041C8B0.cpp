#include "common.h"
extern "C" void func_000DA190(void* p);
extern "C" void func_003D7B40(void* p);
extern "C" void func_0041C8B0(char* self) {
    for (int i = 0; i < 7; i++) {
        func_000DA190(self + i * 24 + 0x12C);
        func_003D7B40(self + i * 32 + 0x4C);
    }
}
