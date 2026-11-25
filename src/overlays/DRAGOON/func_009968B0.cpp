#include "common.h"
extern "C" void func_001F9C80(void* a, void* b);
extern "C" void func_009968B0(void* a, u8* b) {
    func_001F9C80(a, b + 0x4D0);
}
