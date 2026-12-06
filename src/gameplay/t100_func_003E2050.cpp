#include "common.h"
extern "C" char D_007F48A0[];
extern "C" char D_007F48C0[];
extern "C" char D_007F48B0[];
extern "C" char D_007F48F0[];
extern "C" char D_007F4960[];
extern "C" u8 D_00850390[];
extern "C" void func_003E47C0(void* self);
extern "C" void func_00681230(char* buf, const char* fmt, ...);
extern "C" void func_002178B0(void* a, char* s);
extern "C" void func_00217920(void* a, char* s);
extern "C" void func_002194A0(void* t, void* a, char* s, void* b, s32 n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* t, s32 n);
extern "C" void func_003E2050(char* self) {
    u32 tmp[2];
    const char* names[4] = { D_007F48A0, D_007F48C0, D_007F48B0, 0 };
    char buf[32];
    func_003E47C0(self);
    u32 n = *(u32*)(self + 0x92C);
    u32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        for (j = 0; names[j]; j++) {
            func_00681230(buf, D_007F48F0, names[j], i + 1);
            func_002178B0(self + 0x4FC, buf);
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; names[j]; j++) {
            func_00681230(buf, D_007F48F0, names[j], i + 1);
            func_002194A0(tmp, self + 0x4FC, buf, D_007F4960, 1);
            *(void**)tmp = D_00850390;
            CSDLIB_RCPtrAbs_Construct2(tmp, 0);
            func_00217920(self + 0x4FC, buf);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; names[j]; j++) {
            func_00681230(buf, D_007F48F0, names[j], i + 5);
            func_002178B0(self + 0x4FC, buf);
        }
    }
}
