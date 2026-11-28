#include "common.h"
extern "C" void func_003D7B40(void* p);
extern "C" void func_000DA190(void* p);
extern "C" void func_00434D90(u8* self) {
    for (u32 i = 0; i < 5; i++) {
        func_003D7B40(self + (i << 5) + 0x1A8);
    }
    func_000DA190(self + 0x248);
}
