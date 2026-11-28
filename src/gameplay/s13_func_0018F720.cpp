#include "common.h"
extern "C" void func_00304070(void*);
extern "C" int func_003040C0(void*, int);
extern "C" int func_0018F720(char* self, int a, f32* out) {
    if (a) {
        func_00304070(self + 0x570);
        if (func_003040C0(self + 0x570, a)) {
            if (*(int*)(self + 0x5B8)) {
                int n = *(int*)(self + 0x5BC);
                if (n > 0) {
                    *out = (f32)n;
                    return 1;
                }
            }
        }
    }
    return 0;
}
