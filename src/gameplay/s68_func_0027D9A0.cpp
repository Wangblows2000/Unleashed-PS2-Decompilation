#include "common.h"
extern "C" u32 D_0075E280[];
extern "C" void func_0027DA90(void*, int, u32);
extern "C" int func_0027D9A0(char* s, f32 dt) {
    if (*(u8*)(s + 0xE) == 0) return 1;
    *(f32*)s = *(f32*)s - dt;
    if (*(u8*)(s + 0xC) == 0) {
        int a2 = -1;
        unsigned i = 0;
        goto test;
    body:
        if (*(u32*)(*(int*)(s + 0x18) + 8) & D_0075E280[i]) {
            a2 = i;
            goto after;
        }
        i++;
    test:
        if (i < 4) goto body;
    after:
        if (a2 >= 0) func_0027DA90(s, *(int*)(s + 8), D_0075E280[a2]);
    }
    int r = 1;
    if (!(*(f32*)s < 0.0f)) r = 0;
    return r;
}
