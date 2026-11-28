#include "common.h"
extern "C" void func_000DA190(void*);
extern "C" void func_003D7B40(void*);
extern "C" void func_003253C0(char* self) {
    for (int i = 0; i < 2; i++) {
        func_000DA190(self + i * 24 + 0x8C);
        func_003D7B40(self + i * 32 + 0x4C);
    }
}
