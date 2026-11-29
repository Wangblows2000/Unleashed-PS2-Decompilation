#include "common.h"
extern "C" void* func_002C0860(void*, int);
extern "C" void* func_002C0890(void*, int);
extern "C" void* func_002C0940(void*, int);
extern "C" void func_002C3C50(void*);
extern "C" void func_002C7230(void*);
extern "C" void func_002C1E40(void* t) {
    if (func_002C0860(t, 0)) func_002C3C50(func_002C0860(t, 0));
    for (int i = 0; i < 2; i++) { if (func_002C0890(t, i)) func_002C3C50(func_002C0890(t, i)); }
    if (func_002C0940(t, 0)) func_002C7230(func_002C0940(t, 0));
}
