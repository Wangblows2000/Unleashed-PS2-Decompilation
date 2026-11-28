#include "common.h"
extern "C" void func_000D6480(int);
extern "C" void* func_000D6BD0(int);
extern "C" void* func_000F1A30(void*, int, int);
extern "C" void func_000D64A0();
extern "C" void func_000F1870(void*, void*);
extern "C" void func_000F17E0(void* s, int a, int b) {
    func_000D6480(2);
    void* p = func_000D6BD0(0x30);
    if (p) p = func_000F1A30(p, a, b);
    func_000D64A0();
    func_000F1870(s, p);
}
