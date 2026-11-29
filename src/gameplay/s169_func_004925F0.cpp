#include "common.h"
struct T { char pad[0xD0]; void* pD0; char pad2[0x12C0 - 0xD4]; u8 b12C0; };
extern "C" T* func_00164070();
extern "C" void func_0049ACF0(void*, char*);
extern "C" void func_0049E820(T*, int);
extern "C" void func_004A0540(T*);
extern "C" void func_00188D60(T*);
extern "C" void func_004925F0(char* s) {
    T* t = func_00164070();
    func_0049ACF0(t->pD0, s + 0x70);
    func_0049E820(t, 0);
    if (!t->b12C0) func_004A0540(t);
    func_00188D60(t);
}
