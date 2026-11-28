#include "common.h"
extern "C" void func_00184370(u8* a);
extern "C" void func_001F92E0(void* a, void* b);
extern "C" void func_00183560(u8* a, void* b) {
    if (a[0x465] != 0) {
        func_00184370(a);
    }
    func_001F92E0(a + 0x130, b);
    a[0x464] = 1;
}
