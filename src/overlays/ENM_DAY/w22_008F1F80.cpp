/* w22: ENM_DAY 0x008F1F80. Builds a flag word at +0xA48 from two 3-way selectors, then passes it to func_0029BC70 (this+0xA4C, flags). Roles TENTATIVE. */
#include "common.h"
extern "C" void func_0029BC70(void* p, u32 flags);
struct W22S { u8 unk0[0xA48]; u32 unkA48; u8 unkA4C[4]; };
extern "C" void func_008F1F80(W22S* self, s32 a, s32 b) {
    self->unkA48 = 0;
    switch (a) {
    case 0: self->unkA48 |= 2; break;
    case 1: self->unkA48 |= 8; break;
    case 2: self->unkA48 |= 0x20; break;
    }
    switch (b) {
    case 0: self->unkA48 |= 4; break;
    case 1: self->unkA48 |= 0x10; break;
    case 2: self->unkA48 |= 0x40; break;
    }
    func_0029BC70(self->unkA4C, self->unkA48);
}
