#include "common.h"
struct O { char p[0x2C]; int st; };
extern "C" void func_000FD190(O*);
extern "C" void func_000F0CE0(char* s, int i) {
    O** q = (O**)((char*)(i * 4) + (int)s + 0x20C);
    if (*q) {
        func_000FD190(*q);
        (*q)->st = 9;
        *q = 0;
    }
}
