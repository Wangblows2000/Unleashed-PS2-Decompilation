#include "common.h"
struct O32 { char pad[0x70]; u8 f; };
extern "C" void* func_00164070(void*);
extern "C" void func_001E3810(void*);
extern "C" void func_00185C20(void*);
extern "C" void func_001856E0(void*, s32);
extern "C" void func_00176E00(void*);
extern "C" void func_0032FD70(O32* self) {
    void* p = func_00164070(self);
    if (self->f) func_001E3810(p);
    func_00185C20(p);
    func_001856E0(p, 0x2A);
    func_00176E00(self);
}
