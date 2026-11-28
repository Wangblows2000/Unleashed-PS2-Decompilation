// call chain with guard
// Names unknown.
#include "common.h"
extern "C" void* func_00164070();
extern "C" int func_001856C0(void* p, int a);
extern "C" void func_00185C20(void* p);
extern "C" void func_001856E0(void* p, int a);
extern "C" void func_00360F00(void* o);
extern "C" void func_00360830(void* o) {
    void* v = func_00164070();
    if (!func_001856C0(v, 0x20)) {
        func_00185C20(v);
        func_001856E0(v, 1);
        func_001856E0(v, 2);
        func_00360F00(o);
    }
}
