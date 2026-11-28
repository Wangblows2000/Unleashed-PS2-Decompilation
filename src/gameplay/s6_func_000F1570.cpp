#include "common.h"
extern "C" void func_000D6480(int);
extern "C" void* func_000D6BD0(int);
extern "C" void* func_000F17A0(void*, int);
extern "C" void func_000D64A0();
extern "C" void func_000F15F0(void*, void*);
extern "C" void func_000F1570(void* s, int* a) {
    func_000D6480(2);
    void* p = func_000D6BD0(0x14);
    if (p) p = func_000F17A0(p, *a != 0);
    func_000D64A0();
    func_000F15F0(s, p);
}
