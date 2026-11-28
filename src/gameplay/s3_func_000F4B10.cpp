#include "common.h"
extern "C" int func_00164720(void*);
extern "C" void func_001632F0(void*, f32);
extern "C" void func_000F4B10(char* s, char* o) {
    if (func_00164720(s + 0x4C) > 1) func_001632F0(s + 0x4C, *(f32*)(o + 0x10));
}
