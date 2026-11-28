#include "common.h"
extern "C" void* func_00164070();
extern "C" s32 func_0018B590(void* p, void* s);
extern "C" void func_00185900(void* p, void* s);
extern "C" void func_00176D90(char* self) {
    void* p = func_00164070();
    if (*(u32*)(self + 0x68) & 1) {
        if (func_0018B590(p, self)) return;
    }
    if (*(u32*)(self + 0x68) & 4) func_00185900(p, self);
}
