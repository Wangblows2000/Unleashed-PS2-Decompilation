#include "common.h"
extern "C" void func_0029C270(void* self);
extern "C" void func_005246B0(void* self);
extern "C" void func_0052AF30(void* self);
extern "C" void func_0029C220(u8* self) {
    func_0029C270(self);
    if ((*(s32*)(self + 0x34) & 0xFFFFFFFD) != 0) {
        func_0052AF30(self);
    } else {
        func_005246B0(self);
    }
}
