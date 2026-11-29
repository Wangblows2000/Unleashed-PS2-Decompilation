#include "common.h"
struct D { u32 f0; u32 f4; char pad[0x14]; int f1C; char pad2[4]; int f24; };
struct T { char pad[8]; int f8; };
extern "C" int D_00873E98;
extern "C" void func_0051C900(int a, int b, int* x);
extern "C" void func_0051C890(int a, int b, int* x);
extern "C" int func_0051CA60(int a, int b, int* x);
extern "C" void func_0051A7E0(int a, int b, int* x);
extern "C" void func_0051A4F0(int a, int b, int* x);
extern "C" void func_0051B010(int a, int b, int* x);
extern "C" void func_0051C500(int a, int b, int* x);
extern "C" int func_0051A310(T* t, D* d) {
    if (!D_00873E98) return 0;
    u32 f = d->f0;
    int a = d->f24;
    int b = d->f1C;
    int* p = &t->f8;
    t->f8 = 0;
    u32 m = f & 0xC0000;
    if (m & 0x40000) {
        switch (d->f4 & 0xE77) {
        case 1: break;
        case 2: func_0051C900(a, b, p); break;
        case 4: func_0051C890(a, b, p); break;
        case 0x40: if (!func_0051CA60(a, b, p)) return 0; break;
        }
    } else if (m & 0x80000) {
        switch (d->f4 & 0xE77) {
        case 1: break;
        case 2: func_0051A7E0(a, b, p); break;
        case 4: func_0051A4F0(a, b, p); break;
        case 0x10: func_0051B010(a, b, p); break;
        case 0x20: func_0051C500(a, b, p); break;
        }
    }
    return 1;
}
