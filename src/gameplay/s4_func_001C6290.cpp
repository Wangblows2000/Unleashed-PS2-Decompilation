#include "common.h"
struct A { char pad[0x170]; char* o; };
extern "C" void* D_00870FD0;
extern "C" int func_00178630(void*, int);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_0016B4F0(A*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_001C6290(A* a) {
    if (func_00178630(a->o + 0x120, 2)) {
        char o[16];
        func_000DCC90(o, D_00870FD0);
        func_0016B4F0(a, o);
        func_000D2760(o, -1);
    }
}
