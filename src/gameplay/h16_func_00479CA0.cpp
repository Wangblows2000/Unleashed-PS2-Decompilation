#include "common.h"
extern "C" void func_00343390(void* p, s32 v);
extern "C" void func_00479CA0(u8* self) {
    func_00343390(*(void**)(self + 0x198), *(s32*)(self + 0x19C));
    *(s32*)(self + 0x19C) = -1;
}
