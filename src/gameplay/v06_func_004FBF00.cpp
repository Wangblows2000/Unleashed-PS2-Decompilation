#include "common.h"
struct S { char pad0[8]; s32 n8; s32 nC; char pad1[4]; s32 cur; s32 tgt; };
extern void* D_00873A0C;
extern u8 D_00873A08;
extern "C" void func_004FC220(S* self, s32 n);
extern "C" void* func_004FD360(void* p, s32 n);
extern "C" s32 func_006FF190(void* p);
inline void toGround(S* self) {
    s32 c = self->cur;
    if (c == 0x4000 || c == 0x5000 || c == 0x6000) {
        if (func_006FF190(func_004FD360(D_00873A0C, -1))) D_00873A08 = 1;
        func_004FC220(self, 6);
    } else {
        self->tgt = *(volatile s32*)&self->cur;
        func_004FC220(self, 3);
    }
}
extern "C" void func_004FBF00(S* self) {
    if (self->cur == self->tgt) {
        switch (self->cur) {
        case 0x10: case 0x20: case 0x30: case 0x40:
        case 0x100: case 0x200: case 0x300: case 0x400:
            if (!D_00873A08) {
                self->n8 = 0xD;
                self->nC = 0;
                func_004FC220(self, 5);
                break;
            }
        case 0x5000: case 0x6000: case 0x1000: case 0x4000:
            if (func_006FF190(func_004FD360(D_00873A0C, -1))) D_00873A08 = 1;
        default:
            func_004FC220(self, 6);
            break;
        }
    } else {
        switch (self->tgt) {
        case 0x10:
            if (self->cur == 0x1000 || self->cur == 0x100) {
                func_004FC220(self, 8);
            } else {
                self->tgt = self->cur;
                func_004FC220(self, 3);
            }
            break;
        case 0x20:
            if (self->cur == 0x2000) {
                func_004FC220(self, 8);
            } else {
                self->tgt = self->cur;
                func_004FC220(self, 3);
            }
            break;
        case 0x30:
            if (self->cur == 0x3000) {
                func_004FC220(self, 8);
            } else {
                self->tgt = self->cur;
                func_004FC220(self, 3);
            }
            break;
        case 0x40:
            func_004FC220(self, 8);
            break;
        case 0x10000:
            self->tgt = 0x10;
            func_004FC220(self, 3);
            break;
        case 0x20000: case 0x30000: case 0x40000:
            self->tgt = 0x6000;
            func_004FC220(self, 3);
            break;
        case 0x5000: case 0x6000:
            toGround(self);
            break;
        case 0x100000:
            self->n8 = 0xD;
            self->nC = 6;
            func_004FC220(self, 5);
            break;
        default:
            self->tgt = self->cur;
            func_004FC220(self, 3);
            break;
        }
    }
}
