#include "common.h"
extern "C" f32 D_00762130[];
extern "C" f32 D_00762134[];
extern "C" f32 D_00762138[];
extern "C" char D_007F4E30[];
extern "C" u8 D_0087358C;
extern "C" int func_00217440(void* a, void* b, int c);
extern "C" void func_003E4E50(void* self);
extern "C" void func_003E4D70(void* self);
extern "C" void func_003E4CC0(char* self) {
    f32 arr[3];
    arr[0] = D_00762130[0];
    arr[1] = D_00762134[0];
    arr[2] = D_00762138[0];
    bool found;
    u32 i = 0;
    goto test;
body:
    if (func_00217440(self + 0x474, D_007F4E30, ((int*)arr)[i])) {
        found = 1;
        goto done;
    }
    i++;
test:
    if (((int*)arr)[i] != 0) goto body;
    found = 0;
done:
    if (!found) {
        if (D_0087358C) func_003E4E50(self);
        func_003E4D70(self);
    }
}
