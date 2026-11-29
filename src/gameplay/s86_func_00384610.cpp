#include "common.h"
extern "C" char* func_00164070();
extern "C" int func_00680488();
extern char D_007C2DD0[];
struct Cv { char pad[12]; void* vp; };
extern "C" void func_000DB420(Cv*, char*, char*);
extern "C" void func_0037F060(char*, int, int, int, f32);
extern "C" void func_0037E600(char*, int);
extern f32 D_00870468;
extern char D_0084A2C0[];
extern "C" void func_00384610(char* a) {
    char* o = func_00164070();
    int n = func_00680488();
    Cv t;
    f32 q = 4.656613e-10f * (float)(int)n;
    *(f32*)(a + 0x60) = 1.0f + 2.0f * q;
    *(int*)(a + 0x5C) = 0;
    func_000DB420(&t, o + 0xA80, D_007C2DD0);
    t.vp = D_0084A2C0;
    func_0037F060(o, 7, 1, 0, D_00870468);
    func_0037E600(o, 0);
}
