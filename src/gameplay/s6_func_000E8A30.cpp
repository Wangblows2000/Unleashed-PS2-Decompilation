#include "common.h"
extern "C" void* func_000E77B0();
extern "C" void func_001EC8F0(void*, f32);
extern "C" void* func_001F7740();
extern "C" void func_001F79A0(void*);
extern "C" void func_000E8A10(void*);
extern "C" void* func_000E5920();
extern "C" void func_000E5140(void*, f32);
extern "C" void* func_000E8AC0(void*);
extern "C" void func_001EC990(void*, f32);
extern "C" void func_001F79B0(void*);
extern f32 D_008709A8;
extern "C" void* func_000E8A30(void* s) {
    func_001EC8F0(func_000E77B0(), D_008709A8);
    func_001F79A0(func_001F7740());
    func_000E8A10(s);
    func_000E5140(func_000E5920(), D_008709A8);
    void* r = func_000E8AC0(s);
    func_001EC990(func_000E77B0(), D_008709A8);
    func_001F79B0(func_001F7740());
    return r;
}
