#include "common.h"
extern "C" void func_000DBA30(void* p);
extern "C" void func_00473300(u8* self, s32 a1) {
    if (*(void**)(self + 0x170) != 0) {
        *(s32*)(self + 0x360) = a1;
        func_000DBA30(*(void**)(self + 0x170));
    }
}
