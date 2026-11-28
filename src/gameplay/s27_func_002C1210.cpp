#include "common.h"
extern "C" void func_002C11D0(void*, void*);
extern "C" void func_002C12D0(void*, int);
extern "C" int func_002C1210(char* self) {
    if (*(int*)(self + 0x188) <= 0) return 0;
    for (int i = 0; i < 15; i++) {
        func_002C11D0(self + i * 24 + 8, self + (i + 1) * 24 + 8);
    }
    func_002C12D0(self, 15);
    *(int*)(self + 0x188) -= 1;
    return 1;
}
