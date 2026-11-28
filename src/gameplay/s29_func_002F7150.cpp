#include "common.h"
extern "C" void func_000DCD20(void*);
extern "C" void* func_000D6BD0(unsigned);
extern "C" void* func_001FD0A0(void*, int, int);
extern "C" void func_001ECFB0(void*, void*);
extern void* D_00872F48;
extern "C" void func_002F7150(char* p, int a1, int a2, int a3) {
    func_000DCD20(p + 0x30);
    *(int*)(p + 0x28) = a2;
    void* o = func_000D6BD0(0x44);
    void* r = o;
    if (o) r = func_001FD0A0(o, *(int*)(p + 0x28), a3);
    *(void**)(p + 0x2C) = r;
    func_001ECFB0(D_00872F48, r);
}
