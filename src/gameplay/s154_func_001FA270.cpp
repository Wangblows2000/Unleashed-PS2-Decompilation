#include "common.h"
extern "C" void func_00520CF0(void*, int);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA270(void* a0, f32 f) {
    char buf[0x40];
    func_00520CF0(buf, (int)(10430.3779296875f * f));
    func_001FA490(a0, buf);
}
