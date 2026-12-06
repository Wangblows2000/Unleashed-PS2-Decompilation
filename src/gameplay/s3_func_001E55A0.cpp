#include "common.h"
struct S { char p[0x1124]; int f; };
extern "C" char D_007BDE88[], D_007BDEA8[];
extern "C" void* D_00872F48;
extern "C" void func_001E5600(S*, int);
extern "C" void* func_001ED970(void*);
extern "C" void CsdDisp_HandleEvent(void*, char*, char*);
extern "C" void func_001E55A0(S* s) {
    if (s->f) {
        func_001E5600(s, 0);
        CsdDisp_HandleEvent(func_001ED970(D_00872F48), D_007BDE88, D_007BDEA8);
        s->f = 0;
    }
}
