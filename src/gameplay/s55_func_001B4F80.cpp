#include "common.h"
extern "C" void* func_00164070(void);
extern "C" u8 func_0018D430(void* a);
extern "C" f32 func_0016EC60(void* a);
extern "C" void func_0018D420(void* a, s32 b, f32 f);
extern "C" void func_0016E2C0(void* a, s32 b);
extern "C" s32 func_00191D50(void* a, s32 b);
extern "C" void func_00191D70(void* a);
extern "C" void func_001856D0(void* a, s32 b);
extern "C" void func_001B4F80(u8* self) {
    void* o = func_00164070();
    self[0x6A] = func_0018D430(o);
    f32 f = func_0016EC60(o);
    func_0018D420(o, self[0x6A], f);
    if (self[0x6A]) func_0016E2C0(o, 0x66);
    else func_0016E2C0(o, 0x64);
    self[0x68] = 1;
    self[0x69] = 0;
    *(s32*)(self + 0x6C) = 0;
    if (func_00191D50(o, 10)) func_00191D70(o);
    func_001856D0(o, 0x1B);
}
