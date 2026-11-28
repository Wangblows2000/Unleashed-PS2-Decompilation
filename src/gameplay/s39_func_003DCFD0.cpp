#include "common.h"
extern "C" int func_00164070();
extern "C" int func_001856C0(int, int);
extern "C" void func_001856E0(int, int);
extern "C" void func_00360F00(void*);
extern "C" void func_003DCFD0(void* s) {
    int h = func_00164070();
    if (!func_001856C0(h, 0x20)) {
        func_001856E0(h, 1);
        func_001856E0(h, 2);
        func_001856E0(h, 4);
        func_001856E0(h, 0x47);
        func_00360F00(s);
    }
}
