#include "common.h"
extern "C" void* func_002AFD00(void* self);
extern "C" void func_002B0900(void* p, s32 b, s32 c);
extern "C" void func_002AFB80(void* self, s32 u, s32 b, s32 c) {
    void* p = func_002AFD00(self);
    if (p != 0) {
        func_002B0900(p, b != 0, c != 0);
    }
}
