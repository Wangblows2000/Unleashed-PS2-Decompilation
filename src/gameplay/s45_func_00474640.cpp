#include "common.h"
extern "C" char D_007FDA28[];
extern "C" s32 func_00681890(void* a, char* b);
extern "C" s32 func_0039CCF0(void* a, void* b, void* c, void* d);
extern "C" void func_001FA490(void* a, void* b);
extern "C" s32 func_00474640(char* t, void* a, void* b) {
    if (*(void**)(t + 0x374)) {
        if (func_00681890(a, D_007FDA28)) {
            if (func_0039CCF0(*(void**)(t + 0x374), a, b, t + 0xC0)) {
                return 1;
            }
        }
    }
    func_001FA490(b, t + 0xC0);
    return 0;
}
