#include "common.h"
extern "C" void func_00304070(void*);
extern "C" s32 func_003040C0(void*, void*);
extern "C" s32 func_0018F540();
extern "C" s32 func_0018F4C0(char* s, void* k) {
    if (k != 0) {
        func_00304070(s + 0x570);
        if (func_003040C0(s + 0x570, k)) {
            s32 v = *(s32*)(s + 0x5A4);
            if (v == 0) return func_0018F540();
            return v;
        }
        return func_0018F540();
    }
    return 0;
}
