#include "common.h"
struct In { char pad[8]; u32 btn; };
struct S { char pad0[0x194]; s32 mode; char pad1[0x474 - 0x198]; char txt[0x8FC - 0x474]; s32 cur; };
extern "C" s32 func_003E7AD0(S*);
extern "C" void func_003E7AE0(S*);
extern "C" void func_00445F00(S*);
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" In* func_000E19A0(void*);
extern "C" void func_00681230(char*, const char*, ...);
extern "C" s32 func_00217440(void*, char*, const char*);
extern "C" void* func_00364F90();
extern "C" u16 func_0036A100(void*, s32);
extern "C" s32 func_00365570(void*, s32, u32);
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" u8 D_00874C40[];
extern "C" u8 D_008914A0[];
extern "C" const char D_007F4EC0[];
extern "C" const char D_007F4DF0[];
extern "C" const char D_007F4A60[];
extern "C" const char D_007F4A50[];
extern "C" const char D_007F4960[];
static inline void* inst() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_008914A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline bool has(u32 idx) {
    u16 n = func_0036A100(func_00364F90(), idx);
    for (u32 k = 0; k < n; k++) {
        if (func_00365570(func_00364F90(), idx, k)) return true;
    }
    return false;
}
extern "C" void func_003E63E0(S* s) {
    if (func_003E7AD0(s)) return;
    switch (s->mode) {
    case 1: {
        s32 cur = s->cur;
        u32 btn = func_000E19A0(inst())->btn;
        if (btn & 0x10) {
            char buf[0x20];
            if (s->cur >= 0) {
                func_00681230(buf, D_007F4EC0, s->cur + 1);
                if (func_00217440(s->txt, buf, D_007F4A60) || func_00217440(s->txt, buf, D_007F4A50)) {
                    cur--;
                    if (cur < 0) cur = 3;
                }
            } else {
                func_00681230(buf, D_007F4EC0, 1);
                if (func_00217440(s->txt, buf, D_007F4960)) cur = 0;
            }
        } else if (btn & 0x20) {
            char buf[0x20];
            if (s->cur >= 0) {
                func_00681230(buf, D_007F4EC0, s->cur + 1);
                if (func_00217440(s->txt, buf, D_007F4A60) || func_00217440(s->txt, buf, D_007F4A50)) {
                    cur++;
                    if (cur >= 4) cur = 0;
                }
            } else {
                func_00681230(buf, D_007F4EC0, 1);
                if (func_00217440(s->txt, buf, D_007F4960)) cur = 0;
            }
        }
        if (cur != s->cur) {
            func_00445F00(s);
            s->cur = cur;
            func_003E7AE0(s);
        }
        break;
    }
    case 2: {
        s32 cur = s->cur;
        u32 btn = func_000E19A0(inst())->btn;
        if (btn & 0x40) {
            char buf[0x20];
            if (s->cur >= 0) {
                func_00681230(buf, D_007F4DF0, s->cur + 1);
                if (func_00217440(s->txt, buf, D_007F4A60) || func_00217440(s->txt, buf, D_007F4A50)) cur -= 1;
            } else {
                func_00681230(buf, D_007F4DF0, 1);
                if (func_00217440(s->txt, buf, D_007F4960)) cur = 0;
            }
        } else if (btn & 0x10) {
            char buf[0x20];
            if (s->cur >= 0) {
                func_00681230(buf, D_007F4DF0, s->cur + 1);
                if (func_00217440(s->txt, buf, D_007F4A60) || func_00217440(s->txt, buf, D_007F4A50)) cur -= 2;
            } else {
                func_00681230(buf, D_007F4DF0, 1);
                if (func_00217440(s->txt, buf, D_007F4960)) cur = 0;
            }
        } else if (btn & 0x80) {
            char buf[0x20];
            if (s->cur >= 0) {
                func_00681230(buf, D_007F4DF0, s->cur + 1);
                if (func_00217440(s->txt, buf, D_007F4A60) || func_00217440(s->txt, buf, D_007F4A50)) cur += 1;
            } else {
                func_00681230(buf, D_007F4DF0, 1);
                if (func_00217440(s->txt, buf, D_007F4960)) cur = 0;
            }
        } else if (btn & 0x20) {
            char buf[0x20];
            if (s->cur >= 0) {
                func_00681230(buf, D_007F4DF0, s->cur + 1);
                if (func_00217440(s->txt, buf, D_007F4A60) || func_00217440(s->txt, buf, D_007F4A50)) cur += 2;
            } else {
                func_00681230(buf, D_007F4DF0, 1);
                if (func_00217440(s->txt, buf, D_007F4960)) cur = 0;
            }
        }
        if (cur != s->cur) {
            func_00445F00(s);
            bool up;
            if (s->cur < cur) {
                up = true;
                if (cur >= 8) cur %= 8;
            } else {
                up = false;
                if (cur < 0) cur += 8;
            }
            for (u32 i = 0; i < 8; i++) {
                s32 j;
                if (up) j = cur + i; else j = cur - i;
                if (has(j %= 8)) { cur = j; break; }
            }
            s->cur = cur;
            func_003E7AE0(s);
        }
        break;
    }
    }
}
