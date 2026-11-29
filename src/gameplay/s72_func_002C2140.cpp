#include "common.h"
extern "C" void* func_002C0860(void*, int);
extern "C" void* func_002C0890(void*, int);
extern "C" void func_002C2220(void*, int);
extern "C" void func_002C3FA0(void*, int);
extern "C" void func_002C2140(void* t, int a, int b) {
    if (func_002C0860(t, 0)) { func_002C2220(func_002C0860(t, 0), b); func_002C3FA0(func_002C0860(t, 0), a); }
    for (int i = 0; i < 2; i++) { if (func_002C0890(t, i)) { func_002C2220(func_002C0890(t, i), b); func_002C3FA0(func_002C0890(t, i), a); } }
}
