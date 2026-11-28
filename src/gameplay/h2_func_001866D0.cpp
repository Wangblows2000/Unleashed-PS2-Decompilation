#include "common.h"
extern "C" void func_001F94C0(void* a);
extern "C" void func_002BFDC0(void* a, void* b);
extern "C" void func_001866D0(u8* a, f32* b) {
    func_001F94C0(a + 0x640);
    f32 v = *(f32*)(a + 0x660) + b[0];
    *(f32*)(a + 0x660) = v;
    func_002BFDC0(a + 0x468, b);
    *(u64*)(a + 0xD60) = 0;
}
