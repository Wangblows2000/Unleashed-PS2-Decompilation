#include "common.h"
extern "C" void* func_00164070(void* a);
extern "C" void func_00176E00(void* a);
extern "C" void func_00185C20(void* a);
extern "C" void func_001856E0(void* a, s32 b);
extern "C" void func_0020ABF0(u8* a) {
    void* s0 = func_00164070(a);
    func_00176E00(a);
    func_00185C20(s0);
    func_001856E0(s0, 5);
    func_001856E0(s0, 0x48);
}
