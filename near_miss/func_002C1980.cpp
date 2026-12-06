// near miss: 21/29, pointer name+(n-3) lands in v1 instead of t0
#include "common.h"
extern "C" void* func_002C0940(void* self, s32 n);
extern "C" s32 func_00681AF0(const char* s);
extern "C" s32 func_00681230(char* buf, const char* fmt, ...);
extern "C" void func_002C6FA0(void* p, const char* s);
extern "C" char D_007CE4F0[];
extern "C" void func_002C1980(void* self, const char* name) {
    char buf[64];
    void* p = func_002C0940(self, 0);
    s32 n = func_00681AF0(name); s32 k = n - 3; func_00681230(buf, D_007CE4F0, name[k], name[n - 2]);
    if (p) {
        func_002C6FA0(p, buf);
    }
}
