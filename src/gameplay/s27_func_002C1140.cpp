#include "common.h"
struct Ev { int a, b, c, d, e, f; };
extern "C" void func_002C11D0(void*, Ev*);
extern "C" int func_002C1140(char* self, Ev* e) {
    Ev t = *e;
    int n = *(int*)(self + 0x188);
    if (n >= 16) return 0;
    func_002C11D0(self + n * 24 + 8, &t);
    *(int*)(self + 0x188) += 1;
    return 1;
}
