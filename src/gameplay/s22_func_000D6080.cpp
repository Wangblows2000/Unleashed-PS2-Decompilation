#include "common.h"
struct P2 { int a; int b; };
extern "C" void func_000E4450(int*, int*);
extern "C" void func_000E4400(int*, int*);
extern "C" int func_000E43D0(int);
extern "C" int func_000E43A0(int);
extern "C" void func_000D6450();
extern "C" int func_000D64E0(u32);
extern "C" void func_000D5270(int);
extern "C" void func_000D5300(int, int);
extern "C" void func_000D61D0(int);
extern "C" int D_00753F60[];
extern int D_00872C7C, D_00872C84, D_00872C80, D_00872C88, D_00872CA0, D_00872C9C;
extern "C" void func_000D6080() {
    P2 x;
    P2 y;
    func_000E4450(&x.b, &x.a);
    func_000E4400(&y.b, &y.a);
    if (x.a) x.a -= 0x80;
    if (y.a) y.a -= 0x80;
    D_00872C7C = func_000E43D0(x.a);
    D_00872C84 = func_000E43A0(y.a);
    D_00872C80 = x.a;
    D_00872C88 = y.a;
    func_000D6450();
    u32 i = 0;
    do {
        func_000D5270(func_000D64E0(i));
        func_000D5300(func_000D64E0(i), D_00753F60[i]);
        i++;
    } while (i < 12);
    func_000D61D0(0);
    D_00872C9C |= 1;
    D_00872CA0 = 1;
}
