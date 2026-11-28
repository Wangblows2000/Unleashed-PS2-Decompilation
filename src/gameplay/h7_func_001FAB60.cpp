#include "common.h"
extern "C" void func_005F4340(void* p);
extern "C" void func_005F4320(void* p);
extern "C" void func_001FAB60(u8* self, u8* p) {
    if (*(void**)(self + 0x24) != 0) {
        func_005F4340(*(void**)(self + 0x24));
        *(void**)(self + 0x24) = 0;
    }
    *(u8**)(self + 0x24) = p;
    *(u8**)(p + 0xC) = self;
    func_005F4320(p);
}
