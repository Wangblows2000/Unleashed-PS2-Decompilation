#include "common.h"
struct E { char pad[0x20]; s32 f20; };
struct O {
    s32 f0; char pad4[8]; s32 fC;
    char pad10[0x700 - 0x10];
    char m700[4];
    s32 f704;
    E* f708;
    char pad70C[0x718 - 0x70C];
    u16 f718;
    char pad71A[2];
    s32 f71C;
};
extern "C" {
extern char D_00815350[];
s32 func_004F9430(s32, s32, s32, s32, s32);
s32 func_004FA230(s32, s32, s32);
s32 func_004FA270(s32, s32, s32);
s32 func_004FA2B0(s32, s32, s32);
s32* func_004FA330(s32, s32, s32);
s32 func_004F9CB0(s32, void*, void*, s32);
s32 func_004F9AF0(s32, void*, s32);
s32 func_004FA2E0(s32);
s32 func_004F9100(O*);
void func_004FA2F0(s32, s32, s32);
s32 func_004F8D90(O* self, void* p) {
    switch (self->fC) {
    case 0:
        self->f718 = 0;
        self->f71C = 0;
        self->fC = 1;
    case 1: {
        if (func_004F9430(self->f0, 1, 1, 1, 0)) {
            if (func_004FA230(self->f0, -1, -1)) self->f718 |= 1;
            if (func_004FA270(self->f0, -1, -1)) self->f718 |= 4;
            if (func_004FA2B0(self->f0, -1, -1)) self->f718 |= 2;
            self->f71C = *func_004FA330(self->f0, -1, -1);
            u16 fl = self->f718;
            if ((fl & 1) && (fl & 4)) {
                self->fC = 2;
            } else {
                if (fl & 1) self->f718 |= 0x10;
                self->fC = 7;
            }
        }
        break;
    }
    case 2:
        if (func_004F9CB0(self->f0, p, self->m700, 0)) {
            if (func_004FA2E0(self->f0)) {
                if (self->f704) self->f718 |= 8;
                self->fC = (self->f718 & 8) ? 3 : 5;
            } else {
                self->fC = 6;
            }
        }
        break;
    case 3:
        if (func_004F9AF0(self->f0, p, 0)) {
            self->fC = func_004FA2E0(self->f0) ? 4 : 6;
        }
        break;
    case 4:
        if (func_004F9CB0(self->f0, D_00815350, self->m700, 0)) {
            if (func_004FA2E0(self->f0)) {
                if (!self->f704) self->f718 |= 0x20;
                else if (self->f708->f20 != 0x3C4) self->f718 |= 0x20;
                self->fC = 5;
            } else {
                self->fC = 6;
            }
        }
        break;
    case 5:
        if (func_004F9100(self)) self->f718 |= 0x10;
        self->fC = 7;
        break;
    case 6:
        self->f718 |= 0x40;
    case 7:
        func_004FA2F0(self->f0, -1, -1);
        self->fC = 0;
        return 1;
    }
    return 0;
}
}
