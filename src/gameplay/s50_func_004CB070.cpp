#include "common.h"
extern "C" u8* func_00164070(void);
extern "C" void func_0020AEC0(void* p);
extern "C" void func_0049EB10(void* p, s32 n);
extern "C" void func_00185C20(void* p);
extern "C" void func_004CB070(void* self) {
    u8* v = func_00164070();
    if (v[0x12C1] == 0) {
        if (v[0x12C0] == 0) {
            func_0020AEC0(self);
        } else {
            func_0049EB10(v, 0);
            func_00185C20(v);
        }
    }
}
