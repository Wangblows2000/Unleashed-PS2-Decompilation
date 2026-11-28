#include "common.h"
extern "C" int func_00178630(void*, int);
extern "C" void func_0016E330(void*, int);
extern "C" void func_0018F300(char* self) {
    if (func_00178630(self + 0x120, 0xB)) func_0016E330(self, 2);
    else if (func_00178630(self + 0x120, 0xC)) func_0016E330(self, 1);
    else func_0016E330(self, 0);
}
