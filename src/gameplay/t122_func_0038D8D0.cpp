#include "common.h"
extern "C" {
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_00890DB0[];
void func_000E1670(void* p);
void func_000E16E0(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
}
struct Pad { u32 m0; u32 m4; u32 m8; };
extern "C" Pad* func_000E18A0(void* m, s32 a, s32 b);
inline void* GetMgr() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00890DB0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
struct Self { char p0[0x3C]; s32 m3C; u32 m40; };
extern "C" s32 func_0038D820(Self* self, s32 i, u32 m);
extern "C" s32 func_0038D8D0(Self* self, u32 n) {
    Pad* pad = func_000E18A0(GetMgr(), 0, 3);
    u32 got = 0;
    u32 want = 0;
    switch (n) {
    case 5: want |= 2; break;
    case 6: want |= 4; break;
    case 1: want |= 8; break;
    case 2: want |= 0x10; break;
    case 7: want |= 0x20; break;
    case 8: want |= 0x40; break;
    case 9: want |= 0x80; break;
    case 10: want |= 0x100; break;
    }
    if (self->m3C == 0) {
        s32 a = func_0038D820(self, 0, pad->m0 & 2);
        s32 b = func_0038D820(self, 1, pad->m0 & 1);
        if (a && n == 7) got = 0x20;
        if (b && n == 8) got = 0x40;
        if ((a || b) && n == 9) {
            if (++self->m40 >= 2) {
                self->m40 = 0;
                got = 0x80;
            }
        }
        if (a && b && n == 10) got |= 0x100;
    } else if (self->m3C == 2) {
        u32 v = pad->m8;
        if (v & 0x20) got = 2;
        if (v & 0x10) got = 4;
        if (v & 0x8) got = 8;
        if (v & 0x40) got = 0x10;
    } else {
        u32 v = pad->m8;
        if (v & 0x2) got = 2;
        if (v & 0x1) got = 4;
        if (v & 0x4) got = 8;
        if (v & 0x8) got = 0x10;
    }
    if (want == got) return 1;
    if (got != 0) return 2;
    return 0;
}
