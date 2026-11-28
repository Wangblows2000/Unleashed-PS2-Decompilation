#include "common.h"
extern "C" void func_003D85E0(void* a);
extern "C" void func_000DA190(void* a);
extern "C" void func_003D7B40(void* a);
extern "C" void func_003D6D60(char* self) {
    for (int i = 0; i < 2; i++) {
        func_003D85E0(self + i * 16 + 0x90);
        func_000DA190(self + i * 24 + 0x60);
        func_003D7B40(self + i * 32 + 0x20);
    }
}
