#include "common.h"
extern "C" void func_00183F10(u8* a);
extern "C" void func_001F93A0(void* a);
extern "C" void func_00184230(u8* a) {
    if (a[0x464] != 0) {
        func_00183F10(a);
    }
    func_001F93A0(a + 0x190);
}
