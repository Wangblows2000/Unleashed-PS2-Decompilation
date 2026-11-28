#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void func_003F7450(void*, void*, void*, char*);
extern "C" void func_003F7DD0(void* a, void* b, char* c) {
    if (*(u8*)c) {
        void* p = func_000D6BD0(0xB20);
        if (p) func_003F7450(p, a, b, c);
    }
}
