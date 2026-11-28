#include "common.h"
extern "C" void* func_00527A60(void* a);
extern "C" void func_0028FD00(void* self);
extern "C" void func_0028FF10(u8* self) {
    void* p = func_00527A60(*(void**)(self + 0x10));
    if (*(void**)(self + 8) != p) {
        func_0028FD00(self);
    }
    *(void**)(self + 8) = p;
}
