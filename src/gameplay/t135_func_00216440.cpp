#include "common.h"
class UnkVirt_00216440 { public: char pad[0x10]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); };
struct S00216440 {
    char pad0[0x3C];
    UnkVirt_00216440* obj;
    s32 state;
    s32 sub;
    char pad48[0x54 - 0x48];
    char snd[0x80 - 0x54];
    s32 cnt;
};
extern "C" void func_002160C0(void);
extern "C" void* func_000E5920(void);
extern "C" void func_000E52E0(void*);
extern "C" void* func_000E7FB0(void);
extern "C" void* func_000E7FA0(void*);
extern "C" void* func_000E7F90(void*);
extern "C" void func_002C07B0(void*);
extern "C" void func_000FD460(void*, s32, s32, s32, s32);
extern "C" void func_002C0BE0(void*, s32, s32);
extern "C" void func_002C2290(void*);
extern "C" s32 func_000FD610(void*);
extern "C" void func_000FE1A0(void*, void*);
extern "C" void func_002163B0(S00216440*, void*);
extern "C" void func_000FD0C0(void*, s32);
extern "C" void func_000FD190(void*);
extern "C" void func_002C5520(void*, s32);
extern "C" s32 func_000EDEC0(void);
extern "C" s32 func_00216890(S00216440*, f32);
extern "C" void* func_00364F90(void);
extern "C" void func_00368620(void*, s32);
extern "C" void func_00365180(void*);
extern "C" void func_002C1FC0(void*, s32, s32);
extern "C" void* func_000E77B0(void);
extern "C" void* func_001ED970(void*);
extern "C" void func_003A8D90(void*);
extern "C" u8 func_00365270(void*, s32, s32);
extern "C" void* func_0040E580(void);
extern "C" void func_000EF9B0(void*, s32);

extern "C" s32 func_00216440(S00216440* s) {
    switch (s->state) {
    case 0:
        func_002160C0();
        func_000E52E0(func_000E5920());
        s->obj->v4();
        s->sub = 1;
        func_002C07B0(func_000E7FA0(func_000E7FB0()));
        func_000FD460(s->snd, 0x1273, 0xB, 0, 0);
        if (func_000E7FA0(func_000E7FB0())) {
            func_002C0BE0(func_000E7FA0(func_000E7FB0()), 0x3F, 0);
            func_002C0BE0(func_000E7FA0(func_000E7FB0()), 0x40, 0);
        }
        break;
    case 1:
        if (func_000E7FA0(func_000E7FB0())) {
            func_002C2290(func_000E7FA0(func_000E7FB0()));
        }
        s->sub = 2;
    case 2:
        if (func_000FD610(s->snd)) {
            char buf[0x30];
            func_000FE1A0(buf, s->snd);
            func_002163B0(s, buf);
            func_000FD0C0(buf, -1);
            func_000FD190(s->snd);
            if (func_000E7F90(func_000E7FB0())) {
                func_002C5520(func_000E7F90(func_000E7FB0()), 0);
            }
            s->sub = 3;
        }
        break;
    case 3: {
        if (!func_000EDEC0()) {
            s->cnt++;
        }
        if (func_00216890(s, 34.5f)) {
            func_00368620(func_00364F90(), 0xC);
            func_00365180(func_00364F90());
            if (func_000E7FA0(func_000E7FB0())) {
                func_002C1FC0(func_000E7FA0(func_000E7FB0()), 0x3C, 0);
            }
            func_003A8D90(func_001ED970(func_000E77B0()));
            return 2;
        }
        u8 a = func_00365270(func_00364F90(), 0, 1);
        u8 b = func_00365270(func_00364F90(), 0, 4);
        if (a) {
            func_000EF9B0(func_0040E580(), 0xF);
            func_00368620(func_00364F90(), 0x11);
            func_00365180(func_00364F90());
            return 2;
        }
        if (b) {
            func_00368620(func_00364F90(), 8);
            func_00365180(func_00364F90());
            if (func_000E7FA0(func_000E7FB0())) {
                func_002C1FC0(func_000E7FA0(func_000E7FB0()), 9, 0);
            }
            return 2;
        }
        break;
    }
    }
    return 0;
}
