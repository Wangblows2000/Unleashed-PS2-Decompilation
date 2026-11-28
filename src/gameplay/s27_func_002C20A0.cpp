#include "common.h"
extern "C" void* func_002C0860(void*, int);
extern "C" void* func_002C0890(void*, int);
extern "C" void func_002C3EF0(void*, int);
extern "C" void func_002C20A0(void* self, int x) {
    if (func_002C0860(self, 0)) func_002C3EF0(func_002C0860(self, 0), x);
    for (int i = 0; i < 2; i++) {
        if (func_002C0890(self, i)) func_002C3EF0(func_002C0890(self, i), x);
    }
}
