#include "common.h"
extern "C" u8* func_00164070(void);
extern "C" void func_0020A7E0(void* p);
extern "C" void func_00185C20(void* p);
extern "C" void func_001856E0(void* p, s32 n);
extern "C" void func_004A0540(void* p);
extern "C" void func_004CB2D0(void* self) {
    u8* v = func_00164070();
    if (v[0x12C1] == 0) {
        func_0020A7E0(self);
    } else {
        func_00185C20(v);
        func_001856E0(v, 5);
        func_001856E0(v, 0x13);
        if (v[0x12C0] == 0) func_004A0540(v);
    }
}
