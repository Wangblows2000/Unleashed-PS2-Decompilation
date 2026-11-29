#include "common.h"
extern "C" void func_0034DFA0(void*);
extern "C" void func_0034DDE0(void*);
extern "C" void* D_00873380;
extern "C" char* func_0034DE50(char* self) {
    func_0034DFA0(self);
    if (!D_00873380) D_00873380 = self;
    func_0034DDE0(self);
    *(s32*)(self + 0x1FB70) = 0;
    return self;
}
