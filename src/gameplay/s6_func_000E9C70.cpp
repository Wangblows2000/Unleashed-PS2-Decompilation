#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void* func_000EA2A0(void*);
extern "C" void* func_00222DC0(void*);
extern "C" void func_000E9F30(void*, void*);
extern "C" void func_000E9CE0(void*, void*);
extern "C" void* func_000E9C70(char* s) {
    void* p = func_000D6BD0(0x10);
    if (p) p = func_000EA2A0(p);
    func_000E9F30(s, p);
    void* q = func_000D6BD0(0x10);
    if (q) q = func_00222DC0(q);
    func_000E9CE0(s + 8, q);
    return s;
}
