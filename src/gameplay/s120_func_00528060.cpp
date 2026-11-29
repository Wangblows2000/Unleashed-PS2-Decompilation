#include "common.h"
struct F {
    u8 b0;
    u8 b1a : 6; u8 b1b : 1; u8 b1c : 1;
    u8 b2a : 1; u8 b2b : 2; u8 b2c : 5;
    u8 pad[0x15];
};
extern F D_00768CA8;
extern int D_00873E44;
extern int D_00873E40;
extern "C" void func_00538270(void*, int, long, long);
extern "C" int func_005381A0(void*, int, int);
extern "C" void func_00538210(int);
extern char D_0089EB00[];
extern "C" void func_00528060(int a, int b) {
    D_00768CA8.b1b = a;
    D_00768CA8.b1c = b;
    D_00873E44 = 0;
    for (int i = 0; i < 2; i++) {
        func_00538270(D_0089EB00, D_00873E44++, 0x47 + i, *(long*)&D_00768CA8);
    }
    int r = func_005381A0(D_0089EB00, 0x30, D_00873E44);
    D_00873E40 = r;
    func_00538210(r);
}
