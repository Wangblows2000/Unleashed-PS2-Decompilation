#include "common.h"
struct S331 {
    char pad0[0x4C];
    u8 f0 : 1;
    u8 rest : 7;
    char pad4D[0x1D4 - 0x4D];
    void* p1D4;
};
extern "C" void* D_00872F48;
extern "C" char D_0087F7B0[];
extern "C" void func_00331680(S331* s);
extern "C" s32 func_0010D340(void* p);
extern "C" void func_003432D0(void* p);
extern "C" void* func_001ED970(void* p);
extern "C" s32 func_003B31D0(void* p);
extern "C" void func_003B3130(void* p);
extern "C" s32 func_003B31E0(void* p);
extern "C" void func_0033C050(S331* s);
extern "C" void func_0033C0D0(S331* s);
extern "C" void func_00331A00(S331* s);
extern "C" void func_00331570(S331* self) {
    if (!self->f0) {
        self->f0 = 1;
        func_00331680(self);
        if (func_0010D340(D_0087F7B0)) {
            if (self->p1D4) func_003432D0(self->p1D4);
        }
        if (func_003B31D0(func_001ED970(D_00872F48))) {
            func_003B3130(func_001ED970(D_00872F48));
            func_0033C050(self);
            func_0033C0D0(self);
            if (self->p1D4) func_003432D0(self->p1D4);
        }
    }
    if (func_003B31D0(func_001ED970(D_00872F48))) {
        if (func_003B31E0(func_001ED970(D_00872F48))) func_00331A00(self);
        return;
    } else {
        func_00331A00(self);
        return;
    }
}
