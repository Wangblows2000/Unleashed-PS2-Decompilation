#include "common.h"
extern "C" void* func_00364F90(void);
extern "C" s32 func_00367270(void* a, s32 b);
extern "C" u8 func_0046DA20(void* self);
extern "C" void func_00681230(char* out, const char* a, const char* b, s32 c);
extern "C" s32 func_00217440(void* a, char* b, void* c);
extern "C" void func_00218530(void* a, char* b);
extern "C" char D_007FCC68[];
extern "C" char D_007FCC70[];
extern "C" char D_007FCC78[];
extern "C" char D_007FCC80[];
extern "C" char D_007FCD88[];
extern "C" void func_0046BAA0(char* self) {
    char buf[0x20];
    if (*(s32*)(self + 0x58) == 0) {
        s32 i = 0;
        do {
            if (func_00367270(func_00364F90(), i + 3)) {
                if (func_0046DA20(self) == 0) {
                    func_00681230(buf, D_007FCC68, D_007FCC78, i + 0x41);
                } else {
                    func_00681230(buf, D_007FCC68, D_007FCC80, i + 0x41);
                }
                if (func_00217440(self + 0x24C, buf, D_007FCD88) == 0) {
                    func_00218530(self + 0x24C, buf);
                    func_00681230(buf, D_007FCC68, D_007FCC70, i + 0x41);
                    func_00218530(self + 0x24C, buf);
                }
            }
            i++;
        } while ((u32)i < 6);
    }
}
