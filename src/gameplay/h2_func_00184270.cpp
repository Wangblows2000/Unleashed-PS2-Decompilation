#include "common.h"
extern "C" void func_00183F10(u8* a);
extern "C" void func_001F93C0(void* a, void* b);
extern "C" void func_00184270(u8* a, u8* b) {
    if (b[0x464] != 0) {
        func_00183F10(b);
    }
    func_001F93C0(a, b + 0x190);
}
