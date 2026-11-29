#include "common.h"
extern "C" f32 D_00762110[];
extern "C" f32 D_00762114[];
extern "C" f32 D_00762118[];
extern "C" char D_007F48F0[];
extern "C" char D_007F48A0[];
extern "C" void func_00681230(void* d, void* f, void* a, int n);
extern "C" int func_00217440(void* a, void* b, int c);
extern "C" s32 func_003E3D00(char* self) {
    f32 arr[3];
    arr[0] = D_00762110[0];
    arr[1] = D_00762114[0];
    arr[2] = D_00762118[0];
    u32 i = 0;
    goto test;
body:
    {
        char buf[0x20];
        func_00681230(buf, D_007F48F0, D_007F48A0, i + 1);
        int j = 0;
        goto t2;
    b2:
        if (func_00217440(self + 0x4FC, buf, ((int*)arr)[j])) return 0;
        j++;
    t2:
        if (((int*)arr)[j] != 0) goto b2;
    }
    i++;
test:
    if (i < 4) goto body;
    return 1;
}
