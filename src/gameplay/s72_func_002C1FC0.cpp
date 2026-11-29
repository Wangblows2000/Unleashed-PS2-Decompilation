#include "common.h"
extern "C" void* func_002C0860(void*, int);
extern "C" void* func_002C0890(void*, int);
extern "C" void func_002C1F50(void*, int);
extern "C" void func_002C3E10(void*, int);
extern "C" void func_002C1FC0(void* t, int a, int b) {
    if (func_002C0860(t, 0)) { func_002C1F50(func_002C0860(t, 0), b); func_002C3E10(func_002C0860(t, 0), a); }
    for (int i = 0; i < 2; i++) { if (func_002C0890(t, i)) { func_002C1F50(func_002C0890(t, i), b); func_002C3E10(func_002C0890(t, i), a); } }
}
