#include "common.h"
extern "C" void func_00304070(void*);
extern "C" int func_003040C0(void*, int);
extern "C" int func_001788D0(int, int);
extern "C" int func_0018F5B0(char* self, int a) {
    if (func_001788D0(*(int*)(self + 0x37C), 0x2B)) return 1;
    if (a) {
        func_00304070(self + 0x570);
        if (func_003040C0(self + 0x570, a)) {
            bool z = !*(int*)(self + 0x5A8);
            if (z == 0) return 1;
        } else {
            return 1;
        }
    }
    return 0;
}
