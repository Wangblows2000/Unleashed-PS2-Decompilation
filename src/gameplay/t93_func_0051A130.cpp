#include "common.h"
struct D { u32 f0; u32 f4; char pad[0x14]; int f1C; char pad2[4]; int f24; };
extern "C" void func_0051A890(int a, int b, char* x);
extern "C" void func_0051A560(int a, int b, char* x);
extern "C" void func_0051A7E0(int a, int b, char* x);
extern "C" void func_0051A4F0(int a, int b, char* x);
extern "C" void func_0051B010(int a, int b, char* x);
extern "C" void func_0051C500(int a, int b, char* x);
extern "C" int func_0051A130(D* d, char* x) {
    int r = 0;
    u32 m = d->f0 & 0x38000;
    int a = d->f24;
    int b = d->f1C;
    if (m == 0x38000) {
        switch (d->f4 & 0xE77) {
        case 1: break;
        case 2: func_0051A890(a, b, x); r = 1; break;
        case 4: func_0051A560(a, b, x); r = 1; break;
        case 0x10: break;
        }
    } else {
        char* p = 0;
        switch (m) {
        case 0x8000: p = x; break;
        case 0x10000: p = x + 4; break;
        case 0x20000: p = x + 8; break;
        }
        if (p) {
            switch (d->f4 & 0xE77) {
            case 1: break;
            case 2: func_0051A7E0(a, b, p); r = 1; break;
            case 4: func_0051A4F0(a, b, p); r = 1; break;
            case 0x10: func_0051B010(a, b, p); r = 1; break;
            case 0x20: func_0051C500(a, b, p); r = 1; break;
            }
        }
    }
    return r;
}
