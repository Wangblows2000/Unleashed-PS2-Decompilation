#include "common.h"
extern "C" int func_004F73E0();
extern "C" int func_0034E1B0(int);
extern "C" int func_0034E1A0(int);
extern "C" int func_0034E240(int, int);
extern "C" int func_0034E1E0(int, int);
extern "C" void func_004F7630(int, int, int, int);
extern "C" int func_004F7930(int);
extern "C" void func_004FDC90(char*, int, int);
extern "C" void func_004FDCE0(char*);
extern "C" int D_00873380;
extern "C" int func_004FC7A0(char* t) {
    if (!func_004F73E0()) return -100;
    int a = func_004F73E0();
    int b = func_0034E1B0(D_00873380);
    int c = func_0034E1A0(D_00873380);
    func_004F7630(a, b, 0xC, c);
    int i = 0;
    do {
        int p = func_004F73E0();
        int q = func_0034E240(D_00873380, i);
        int r = func_0034E1E0(D_00873380, i);
        func_004F7630(p, q, 0x5488, r);
        i++;
    } while (i < 6);
    int j = 0;
    do {
        int x = func_004F7930(func_004F73E0());
        if (*(int*)(t + x * 292 + j * 40 + 0x44) == 0) func_004FDC90(t, j, 4);
        j++;
    } while (j < 7);
    func_004FDCE0(t);
    return 0;
}
