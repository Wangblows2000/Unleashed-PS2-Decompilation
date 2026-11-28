#include "common.h"
extern "C" void func_00304070(void*);
extern "C" int func_003040C0(void*, int);
extern "C" int func_0018F640(char* self, int a) {
    if (a) {
        func_00304070(self + 0x570);
        if (func_003040C0(self + 0x570, a)) {
            bool z = !*(int*)(self + 0x5AC);
            if (z != 0) return 1;
        }
    }
    return 0;
}
