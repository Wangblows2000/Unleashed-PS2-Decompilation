#include "common.h"
extern "C" void SquirrelObject_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" s32 func_003083A0(void* v) {
    if (v) {
        char* t = (char*)v;
        if (t) {
            SquirrelObject_Destruct(t, -1);
            func_000D6BF0(t);
        }
    }
    return 0;
}
