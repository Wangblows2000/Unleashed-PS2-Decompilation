#include "common.h"
struct H { char p[4]; u16 f4; };
struct T {
    char p0[0x2C0]; char f2C0[0x5C]; H* f31C; char p320[0x4EC]; char f80C[0x18]; char f824[0x21F];
    u8 fA43; char pA44[0x39]; u8 fA7D;
};
extern "C" s32 D_0087F7B0[];
extern "C" s32 D_0087F7C4[];
extern "C" char D_007FA9C0[];
extern "C" char D_007FA9D0[];
extern "C" s32 func_00216E60(void*);
extern "C" char* func_00681230(char*, const char*);
extern "C" s32 func_00217440(void*, char*, s32);
extern "C" s32 func_002173B0(void*, char*);
extern "C" s32 func_00324B20(s32);
extern "C" void func_00442D80(T*);
extern "C" void func_004424F0(T*);
extern "C" s32 func_00445200(T*);
extern "C" s32 func_0010D340(void*);
extern "C" void func_00216E70(void*);
extern "C" s32 func_003ADD20(T*);
extern "C" void func_00443110(T* self) {
    char buf[0x20];
    char* s;
    if (D_0087F7B0[0] == 0x2E) {
        if (func_00216E60(self->f824)) s = self->f824;
        else s = self->f80C;
        func_00681230(buf, D_007FA9C0);
    } else {
        s = self->f80C;
        if (D_0087F7C4[0] == 0) func_00681230(buf, D_007FA9D0);
        else func_00681230(buf, D_007FA9C0);
    }
    if (!func_00216E60(s)) return;
    if (func_00217440(s, buf, 0)) return;
    if (!func_002173B0(s, buf)) return;
    if (D_0087F7B0[0] == 0x2E) {
        if (func_00324B20(3)) func_00442D80(self);
        else func_004424F0(self);
    } else if (func_00445200(self)) {
        if (!func_0010D340(D_0087F7B0)) func_00216E70(self->f80C);
        if (func_003ADD20(self)) func_00216E70(self->f2C0);
        func_00216E70(self->f824);
        H* h = self->f31C;
        if (h) {
            h->f4 |= 1;
            self->f31C = 0;
        }
        self->fA43 = 1;
        self->fA7D = 5;
    }
}
