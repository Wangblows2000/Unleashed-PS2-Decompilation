#include "common.h"
extern "C" void func_000D6700(void*);
extern "C" void func_002C2A10(char* self) {
    for (int i = 0; i < 2; i++) {
        void** p = (void**)(self + i * 20 + 0x1C);
        if (*p) {
            func_000D6700(*p);
            *p = 0;
        }
    }
}
