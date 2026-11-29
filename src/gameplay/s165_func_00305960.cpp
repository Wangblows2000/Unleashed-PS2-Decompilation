#include "common.h"
extern "C" void func_005182E0(void*, void*);
extern "C" void func_0030B0B0(void*, void*);
extern "C" void func_00305960(void* self, char*** a) {
    char buf[0x40];
    func_005182E0(buf, *(char**)(**a + 0xDC) + 0x100);
    func_0030B0B0(self, buf);
}
