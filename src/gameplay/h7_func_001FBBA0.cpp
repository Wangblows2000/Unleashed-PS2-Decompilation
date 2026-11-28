#include "common.h"
extern "C" void func_005F4340(void* p);
extern "C" void func_005F4320(void* p);
extern "C" void func_001FBBA0(u8* self, u8* p) {
    if (*(void**)(self + 0x20) != 0) {
        func_005F4340(*(void**)(self + 0x20));
        *(void**)(self + 0x20) = 0;
    }
    *(u8**)(self + 0x20) = p;
    *(u8**)(p + 0xC) = self;
    func_005F4320(p);
}
