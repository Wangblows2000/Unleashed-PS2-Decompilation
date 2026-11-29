#include "common.h"
#define GS_SET_DISPFB(fbp, fbw, psm, dbx, dby) ((u64)(fbp) | ((u64)(fbw) << 9) | ((u64)(psm) << 15) | ((u64)(dbx) << 32) | ((u64)(dby) << 43))
#define GS_SET_DISPLAY(dx, dy, magh, magv, dw, dh) ((u64)(dx) | ((u64)(dy) << 12) | ((u64)(magh) << 23) | ((u64)(magv) << 27) | ((u64)(dw) << 32) | ((u64)(dh) << 44))
struct Disp { u16 m0; u16 m2; char p0[0x10]; u16 m14; char p1[0xB8 - 0x16]; s32 mB8; char p2[0xE8 - 0xBC]; u32 mE8; };
struct Self { char p0[0x30]; Disp d; };
extern "C" {
extern u8 D_00872838;
s32 func_00537150(s32 a);
void func_00500C10(Self* s, s32 a);
}
extern "C" void func_004FFC00(Self* self) {
    Disp* d = &self->d;
    u32 w = *(u16*)((char*)self + 0x40);
    u32 h = *(u16*)((char*)self + 0x42);
    u32 il = h < 0x101;
    u32 mag;
    switch (w) {
    case 0x140: mag = 7; break;
    case 0x200: mag = 4; break;
    case 0x280: mag = 3; break;
    }
    s32 old = func_00537150(d->mB8);
    func_00500C10(self, 2);
    func_00537150(old);
    *(volatile u64*)0x12000000 = 0xFF25;
    *(volatile u64*)0x12000070 = GS_SET_DISPFB(d->mE8, w >> 6, d->m14, 0, 0);
    if (D_00872838) {
        D_00872838 = 0;
    } else {
        switch (d->m2) {
        case 0x50:
            *(volatile u64*)0x12000080 = GS_SET_DISPLAY(0x138, 0x32, mag >> 1, il, 0x4FF, 0x1BF);
            break;
        case 2:
            if (d->m0 == 1) *(volatile u64*)0x12000080 = GS_SET_DISPLAY(0x27C, 0x32, mag, 0, 0x9FF, (h << il) - 1);
            else *(volatile u64*)0x12000080 = GS_SET_DISPLAY(0x27C, 0x19, mag, 0, 0x9FF, h - 1);
            break;
        case 3:
            if (d->m0 == 1) *(volatile u64*)0x12000080 = GS_SET_DISPLAY(0x290, 0x48, mag, 0, 0x9FF, (h << il) - 1);
            else *(volatile u64*)0x12000080 = GS_SET_DISPLAY(0x290, 0x24, mag, 0, 0x9FF, h - 1);
            break;
        }
    }
    *(volatile u64*)0x120000D0 = 0;
}
