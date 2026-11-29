#include "common.h"
extern "C" void func_0067ECC8(void* p, int v, int n);
extern "C" void* func_00364F90();
extern "C" u32 func_0036A100(void* a, int b);
extern "C" int func_00365570(void* a, int b, u32 c);
extern "C" void func_003E47C0(char* self) {
    int k = *(int*)(self + 0x90C);
    func_0067ECC8(self + 0x930, -1, 0x78);
    u32 n = func_0036A100(func_00364F90(), k) & 0xFFFF;
    int cnt = 0;
    u32 i = 0;
    goto test;
body:
    if (func_00365570(func_00364F90(), k, i)) {
        *(u32*)(self + 0x930 + cnt * 4) = i;
        cnt++;
    }
    i++;
test:
    if (i < n) goto body;
    *(int*)(self + 0x92C) = cnt;
}
