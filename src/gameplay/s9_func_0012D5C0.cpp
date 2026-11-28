#include "common.h"
struct T { char pad[0x24]; s32* arr; s32 n; char pad2[0x64-0x2C]; s32 m; };
extern "C" void func_00136C80(T* t, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void func_0012D5C0(void* unused, T* t, s32 cnt) {
    for (; cnt > 0; cnt--) {
        s32 k = t->arr[*(volatile s32*)&t->n - 1];
        t->n--;
        func_00136C80(t, k, 0, t->m - 1 - k, 0, 0);
    }
}
