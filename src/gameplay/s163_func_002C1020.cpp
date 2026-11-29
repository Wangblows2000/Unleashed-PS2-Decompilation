#include "common.h"
extern "C" void func_002C0BE0(void*, int, int);
extern "C" void func_002C1020(void* p, int a, int b) {
    if (a < 7) {
        a = b + (a * 3 + 0x27);
    } else if (a == 7) {
        a = 0x3C;
    } else if (a == 8) {
        a = 0x3D;
    }
    func_002C0BE0(p, a, 0);
}
