#include "common.h"
extern "C" void func_000D6700(void*);
extern "C" void func_002F3390(char* p) {
    for (int i = 0; i < 0x28; i++) {
        char* q = p + i * 4;
        if (*(void**)(q + 0xC)) {
            func_000D6700(*(void**)(q + 0xC));
            *(void**)(q + 0xC) = 0;
        }
        *(void**)(q + 0xAC) = 0;
    }
}
