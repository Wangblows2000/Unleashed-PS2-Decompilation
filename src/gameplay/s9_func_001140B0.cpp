#include "common.h"
struct T { char pad0[0x28]; char x[0x2C]; char* arr; s32 n; };
extern "C" void func_00114360(char* a, s32 z, void* buf, T* t, void* x, void* buf2);
extern "C" void func_001140B0(T* t) {
    char buf[0x40];
    for (s32 i = 0; i < t->n; i++) {
        func_00114360(t->arr + i * 0x90, 0, buf, t, t->x, buf);
    }
}
