#include "common.h"
struct S4 { s32 a, b, c, d; };
extern "C" {
void func_000D0230(void* p);
void func_000D02D0(void* p);
void func_00539F80(void* o, void* d, void* l);
void func_000D0320(void* p, s32 a, s32 b);
void func_00501480(void* p, s32 n);
extern void* D_00872C08;
extern s8 D_00872C04;
extern char D_00874500[];
extern char D_0089B350[];
extern void* D_00873BC4;
extern S4 D_0087C32C;
}
inline void* inst() {
    if (D_00872C08 == 0) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_0089B350);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    return D_00872C08;
}
extern "C" void func_00501290(s32 mode) {
    switch (mode) {
    case 0:
        func_00501480(D_00873BC4, 2);
        D_0087C32C.c = 60;
        func_000D0320(inst(), 9, 0);
        break;
    case 1:
        func_00501480(D_00873BC4, 3);
        D_0087C32C.c = 50;
        func_000D0320(inst(), 9, 3);
        break;
    case 2:
        func_00501480(D_00873BC4, 0x50);
        D_0087C32C.c = 60;
        break;
    }
    D_0087C32C.a = D_0087C32C.c;
    D_0087C32C.b = D_0087C32C.c;
    D_0087C32C.d = D_0087C32C.a / D_0087C32C.b;
}
