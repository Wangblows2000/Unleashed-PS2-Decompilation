#include "common.h"
extern "C" char* D_008712EC;
struct Str16 { char b[16]; };
extern "C" char* func_00164070(...);
extern "C" void func_0016E2C0(void*, s32);
extern "C" u8 func_00184920(void*);
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_0016E590(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_0020DF70(char* a) {
    char* s = func_00164070();
    func_0016E2C0(func_00164070(a), 0x7F);
    *(u8*)(a + 0x68) = 1;
    *(u8*)(a + 0x69) = func_00184920(s);
    if (*(volatile u8*)(a + 0x69) != 0) {
        Str16 l;
        func_000DCC90(&l, D_008712EC);
        func_0016E590(s, &l);
        func_000D2760(&l, -1);
    }
    *(u8*)(a + 0x6A) = 0;
}
