#include "common.h"
extern "C" void func_006B2CD0(void*, int);
extern "C" int func_00681890(void*, void*);
extern "C" void func_006B3548(void*, int);
extern "C" void func_006B1CF8(void*, int, int);
extern "C" void func_006B1B40(void*, int);
extern "C" void func_006B1360(void*, void*, int);
extern "C" char D_007D36D0[];
extern "C" char D_007D36F0[];
struct E { int a, b, c; int f0C; int f10; int p[4]; };
extern "C" void func_0031D030(char* s, int idx, void* n) {
    E* arr = (E*)(s);
    int j = idx * 36; void* h = *(void**)(j + (int)arr + 0x28);
    int* p = &arr[idx].f0C;
    func_006B2CD0(h, arr[idx].f0C);
    if (!func_00681890(n, D_007D36D0) || !func_00681890(n, D_007D36F0)) {
        func_006B3548(h, 2);
        func_006B1CF8(h, 1, 1);
    } else {
        func_006B1CF8(h, 1, 1);
    }
    func_006B1B40(h, 1);
    func_006B1360(h, n, 0);
    arr[idx].f10 = *p;
}
