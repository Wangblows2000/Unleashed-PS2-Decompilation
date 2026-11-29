#include "common.h"
struct S { void* p0; s16 h4; u8 b6; u8 b7; s32 st; s32 n; };
struct TE { void* a; s32 b; };
extern "C" TE D_007648B0[];
extern "C" char D_007F9700[];
extern "C" void func_0042D7A0(S*);
extern "C" void* func_00364F90();
extern "C" s32 func_0036D3E0(void*);
extern "C" void func_0036D390(void*, s32);
extern "C" s16 func_0036D370(void*);
extern "C" void func_003F4AB0(void*, void*);
extern "C" s32 func_003F4D10(void*);
extern "C" void func_0036B920(void*, s16, s32);
extern "C" void func_00681230(char*, const char*, ...);
extern "C" void func_00533280(s32);
extern "C" void func_005332D0(s32, s32, char*);
extern "C" void func_0042D360(S* s) {
    if (!s->p0 && s->st != 0x65) return;
    s16 h = s->h4;
    if (h >= 0 && h < 0x70) {
        func_0042D7A0(s);
    } else if (h < 0x70 && s->b6) {
        if (s->st == 0) {
            if (func_0036D3E0(func_00364F90()) == 1) {
                func_0036D390(func_00364F90(), 2);
                s->st = 1;
                s->n = 0;
            }
        }
        s->n++;
        if (s->st == 1) {
            if (s->n > 10) s->st++;
        } else if (s->st == 2) {
            s16 r = func_0036D370(func_00364F90());
            if (r >= 0 && r < 0x70) {
                func_003F4AB0(s->p0, D_007648B0[s->h4].a);
                s->st++;
            } else {
                func_0036D390(func_00364F90(), 3);
                s->st = 0;
            }
        } else if (s->st == 3) {
            if (func_003F4D10(s->p0)) {
                func_0036B920(func_00364F90(), s->h4, 1);
                func_0036D390(func_00364F90(), 3);
                s->st = 0;
                s->b6 = 1;
            }
        }
        char buf[0x40];
        func_00681230(buf, D_007F9700, s->st);
        func_00533280(-1);
        func_005332D0(1, 0x26, buf);
    }
}
