#include "common.h"
struct S { int a; int pad; unsigned sz:30; unsigned g:1; unsigned f:1; };
extern "C" void* D_00872F58;
extern "C" void func_00552AF0(void*, int, int, int);
extern "C" void func_001FD3D0(S* s) {
    if (!(*(volatile unsigned*)((char*)s + 8) & 0x80000000)) {
        func_00552AF0(D_00872F58, s->a, s->sz << 4, 0x16);
    }
}
