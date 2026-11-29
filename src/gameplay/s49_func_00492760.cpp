#include "common.h"
extern "C" char* func_00164070(char*);
extern "C" void func_000DCC90(char*, int);
extern "C" void func_0016E760(char*, char*);
extern "C" void func_000D2760(char*, int);
extern "C" void func_001B5C90(char*);
extern "C" int D_00872458;
extern "C" void func_00492760(char* self) {
    char* p = func_00164070(self);
    if (*(u8*)(p + 0x12C0)) {
        char t[0x10];
        func_000DCC90(t, D_00872458);
        func_0016E760(p, t);
        func_000D2760(t, -1);
    } else {
        func_001B5C90(self);
    }
}
