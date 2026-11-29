#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" void* func_00364F90(void);
extern "C" s32 func_0036A6C0(void*, s32, s32);
extern "C" s32 func_0010D330(void*);
extern "C" s32 func_000E7490(void*);
extern "C" void func_00367AC0(void*, s32, s32, s32);
extern "C" void func_003695B0(void*);
extern "C" void* func_000E7FB0(void);
extern "C" void* func_000E7FA0(void*);
extern "C" void* func_000E7F90(void*);
extern "C" void func_002C1300(void*);
extern "C" void func_002C1FC0(void*, s32, s32);
extern "C" void func_002C4C20(void*);
extern "C" s32 func_000E7D50(void*);
extern "C" u16 func_0036ABB0(void*);
extern "C" s32 func_0036AD10(void*, u16);
extern "C" s32 func_0010CF00(u16);
extern "C" void func_0010D8D0(void*, s32);
extern "C" void* func_0040E580(void);
extern "C" void func_0040E5B0(void*, u16);
extern "C" void func_000EF9B0(void*, s32);
extern "C" void func_00324B40(void);
extern "C" void func_000D9250(void*, s32);
struct O { char pad[0x58]; s32 state; };
static inline void fin() {
    if (func_000E7FA0(func_000E7FB0())) {
        func_002C1300(func_000E7FA0(func_000E7FB0()));
        func_002C1FC0(func_000E7FA0(func_000E7FB0()), 9, 0);
    }
    if (func_000E7F90(func_000E7FB0())) {
        func_002C4C20(func_000E7F90(func_000E7FB0()));
    }
}
extern "C" void func_000EF690(O* self) {
    s32 r = 0xC;
    switch (self->state) {
    case 1:
        if (func_0036A6C0(func_00364F90(), r, 0)) {
            if (func_0010D330(D_0087F7B0)) {
                func_00367AC0(func_00364F90(), func_000E7490(D_0087F7B0), 0, 1);
                r = 0x13;
            } else {
                func_003695B0(func_00364F90());
                r = 6;
            }
        } else {
            r = 9;
        }
        fin();
        break;
    case 2:
        if (!func_000E7D50(D_0087F7B0)) {
            u16 id = func_0036ABB0(func_00364F90());
            if (func_0036AD10(func_00364F90(), id) && !func_0036A6C0(func_00364F90(), 0, 1)) {
                func_0010D8D0(D_0087F7B0, func_0010CF00(id));
                func_0040E5B0(func_0040E580(), id);
                func_000EF9B0(func_0040E580(), 4);
                r = 0x13;
            } else {
                r = 7;
            }
            fin();
        } else {
            r = 0x1A;
            if (func_000E7FA0(func_000E7FB0())) {
                func_002C1300(func_000E7FA0(func_000E7FB0()));
            }
            if (func_000E7F90(func_000E7FB0())) {
                func_002C4C20(func_000E7F90(func_000E7FB0()));
            }
        }
        break;
    case 3:
        r = 4;
        break;
    case 4:
        r = 4;
        break;
    }
    func_00324B40();
    func_000D9250(self, r);
}
