#include "common.h"
extern "C" s32 D_0087393C;
extern "C" void func_004CB8B0(void* a, int b, f32 f);
struct E { char pad[0x30]; f32 a; f32 b; char pad2[8]; };
struct T { char pad[0x5A8]; void* o; char pad2[0x648 - 0x5AC]; f32 f648; char pad3[0x694 - 0x64C]; E* arr; };
extern "C" void func_004751D0(T* t, s32 i) {
    f32 f;
    if (i == -1) {
        f = t->f648;
    } else {
        f = t->arr[i].a;
        t->f648 = f;
    }
    func_004CB8B0(t->o, i, f);
    if (D_0087393C) {
        t->f648 = t->arr[i].b;
    }
}
