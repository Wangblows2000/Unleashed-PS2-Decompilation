#include "common.h"
extern "C" s32 func_0046A340(void);
extern "C" u8 func_0046DA20(void* self);
extern "C" void func_00681230(char* out, const char* a, const char* b, s32 c);
extern "C" s32 func_002173B0(void* a, char* b);
extern "C" void func_0046C200(void* self);
extern "C" char D_007FCC68[];
extern "C" char D_007FCC78[];
extern "C" char D_007FCC80[];
struct S469290 {
    char pad[0x2C];
    unsigned char f0:2; unsigned char f2:1; unsigned char f3:5;
    unsigned char b2d;
    char pad2[0x24C - 0x2E];
    char sub[1];
};
extern "C" void func_00469290(S469290* self) {
    char buf[0x20];
    if ((self->b2d & 1) == 0) {
        if (self->f2) {
            s32 i = func_0046A340();
            if (i >= 0) {
                if (func_0046DA20(self) == 0) {
                    func_00681230(buf, D_007FCC68, D_007FCC78, i + 0x41);
                } else {
                    func_00681230(buf, D_007FCC68, D_007FCC80, i + 0x41);
                }
                if (func_002173B0(self->sub, buf)) {
                    func_0046C200(self);
                }
            }
        }
    }
}
