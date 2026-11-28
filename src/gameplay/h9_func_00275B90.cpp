#include "common.h"
extern "C" void* func_000D6BD0(s32 size);
extern "C" void* func_00275BE0(void* obj, u8* owner);
extern "C" void func_00275B90(u8* self) {
    void* p = func_000D6BD0(0x60);
    if (p != 0) {
        p = func_00275BE0(p, self);
    }
    *(void**)(self + 0xC) = p;
}
