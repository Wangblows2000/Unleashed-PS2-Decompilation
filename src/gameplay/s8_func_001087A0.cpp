#include "common.h"
struct L { int a, b, c, d; char pad[0x30]; };
extern "C" int func_0065D770(int, int);
extern "C" void func_0065F358(int, L*);
extern "C" void func_0065DDB8(int, int, int);
extern "C" int func_0065DA00(int);
extern "C" void func_001087A0(int a, int b) {
    L l;
    int h = func_0065D770(a, 1);
    if (h >= 0) {
        func_0065F358(a, &l);
        func_0065DDB8(h, b, l.c);
        func_0065DA00(h);
    }
}
