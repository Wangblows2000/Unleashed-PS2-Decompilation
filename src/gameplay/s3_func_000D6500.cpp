#include "common.h"
struct O { char p[0x30]; };
extern "C" O D_00877280[];
extern "C" void func_000D52F0(void*);
extern "C" void func_000D52E0(void*);
extern "C" void func_000D6500(int i) {
    O* p = &D_00877280[i];
    if (i == 10) func_000D52F0(p);
    else func_000D52E0(p);
}
