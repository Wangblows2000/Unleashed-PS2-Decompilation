#include "common.h"
struct S { char p[0x68]; u8 f68; };
extern "C" void* D_00872F48;
extern "C" char D_007F1DE8[];
extern "C" char D_007F1DE0[];
extern "C" void* func_00164070();
extern "C" void* func_001ED970(void* p);
extern "C" void func_0039F920(void* p, void* a, void* b);
extern "C" void func_003BEC10(S* s) {
    func_00164070();
    if (s->f68) {
        func_0039F920(func_001ED970(D_00872F48), D_007F1DE8, D_007F1DE0);
        s->f68 = 0;
    }
}
