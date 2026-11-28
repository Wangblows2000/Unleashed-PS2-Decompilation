#include "common.h"
extern "C" void func_002C1C10(void*, int);
extern "C" void* func_002C0890(void*, int);
extern "C" int func_002C1D80(void*);
extern "C" void func_002C1C70(void*, int);
extern "C" void func_002C2470(void*);
extern "C" void func_002C1CF0(void* self) {
    func_002C1C10(self, 0);
    if (func_002C0890(self, 0) && func_002C1D80(func_002C0890(self, 0)))
        func_002C1C70(self, 0);
    else
        func_002C1C10(self, 0);
    func_002C2470(self);
}
