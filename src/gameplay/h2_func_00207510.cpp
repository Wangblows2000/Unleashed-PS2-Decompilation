#include "common.h"
extern "C" void* func_00164070(void* a);
extern "C" void* func_00189FC0(void* a);
extern "C" void func_00185C20(void* a);
extern "C" void func_001871F0(void* a);
extern "C" void func_0027D970(void* a);
extern "C" void func_001856E0(void* a, s32 b);
extern "C" void func_00207510(void* a) {
    void* s1;
    void* s0 = func_00164070(a);
    s1 = func_00189FC0(s0);
    func_00185C20(s0);
    func_001871F0(s0);
    func_0027D970(s1);
    func_001856E0(s0, 6);
}
