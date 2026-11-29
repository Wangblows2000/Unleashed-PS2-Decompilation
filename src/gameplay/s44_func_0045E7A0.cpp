#include "common.h"
extern "C" void func_003D7F00(void*);
extern "C" void func_000DA190(void*);
extern "C" void func_003D7B40(void*);
extern "C" void func_0045E7A0(char* self) {
    u32 i;
    func_003D7F00(self + 0x224);
    i = 0;
    do {
        func_000DA190(self + i * 0x18 + 0x1F4);
        func_003D7B40(self + (i << 5) + 0x1B4);
        i++;
    } while (i < 2);
}
