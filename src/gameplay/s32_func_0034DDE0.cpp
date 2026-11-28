#include "common.h"
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_0034DCD0(void*);
extern "C" void func_0034DD10(void*, u8);
extern "C" void func_0034DDE0(char* self) {
    func_0067ECC8(self, 0, 0x1FB70);
    func_0034DCD0(self + 4);
    for (s32 i = 0; i < 6; i++) {
        func_0034DD10(self + 0x18 + i * 0x5490, i);
    }
}
