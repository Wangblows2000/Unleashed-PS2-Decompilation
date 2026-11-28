#include "common.h"
extern "C" void* func_00164070();
extern "C" void func_00176D50(void*);
extern "C" void func_00185AB0(void*, f32);
extern "C" void func_001856D0(void*, s32);
extern "C" void func_0020AB00(void* a) {
    void* s = func_00164070();
    func_00176D50(a);
    func_00185AB0(s, -1.0f);
    func_001856D0(s, 5);
    func_001856D0(s, 0x15);
    func_001856D0(s, 0x48);
}
