#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void CVector_Construct74(void*, void*, void*, char*);
extern "C" void func_003F7DD0(void* a, void* b, char* c) {
    if (*(u8*)c) {
        void* p = func_000D6BD0(0xB20);
        if (p) CVector_Construct74(p, a, b, c);
    }
}
