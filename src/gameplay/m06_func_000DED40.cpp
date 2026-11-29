#include "common.h"
struct T { int p0; int p4; };
extern "C" u32 D_00872CBC;
extern "C" int D_00872CB8;
extern "C" void func_005256E0(int, int);
extern "C" void func_00525710(int, int, int, int);
extern "C" int func_000DEC80();
extern "C" void func_00525EF0(int);
extern "C" void func_00525660(int);
extern "C" void func_00525760(int, int, int, int);
extern "C" void func_00526050(int, int, int, int);
extern "C" void func_000DED40(T* t, u32 flags) {
    int m;
    u32 hi;
    D_00872CBC = flags;
    if (t->p0) {
        hi = flags & 0x10000000;
        if (hi) m = 2; else m = 4;
        func_005256E0(t->p0, t->p4);
        func_00525710(0, 0, 0, 0);
        D_00872CBC |= 0x20000000;
    } else {
        hi = flags & 0x10000000;
        if (hi) m = 1; else m = 2;
    }
    D_00872CB8 = m;
    if (!hi) func_00525EF0(func_000DEC80());
    int a, b, c;
    switch (flags & 0xF0) {
    case 0x20: func_00525660(0); a = 1; break;
    case 0x10: func_00525660(1); a = 1; break;
    case 0x40: case 0x80: a = 1; break;
    case 0: default: func_00525660(1); a = 0; break;
    }
    switch (flags & 3) {
    case 1: c = 2; break;
    case 2: c = 1; break;
    case 0: default: c = 0; break;
    }
    switch (flags & 0xF00) {
    case 0x200: b = 1; break;
    case 0x400: b = 2; break;
    case 0x100: default: b = 0; break;
    }
    if (!hi) func_00526050(m, a, b, c);
    else func_00525760(m, a, b, c);
}
