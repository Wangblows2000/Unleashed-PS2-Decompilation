/*
 * func_004FFF90 -- SLUS_218.46, 0x004FFF90, 1164 bytes. Names are placeholders.
 * Builds three register-setting packets with func_005381A0/func_00538270 (register ids and 64-bit values
 * look like GS register settings: FRAME, ZBUF, SCISSOR, TEST, ALPHA, ...). TENTATIVE: all field meanings.
 */
#include "common.h"
struct S12nSub004FFF90 {
    u8 pad0[0xE];
    u16 unkE;
    u8 pad10[0x4];
    u16 unk14;
    u16 unk16;
    u8 pad18[0xE4 - 0x18];
    u32 unkE4;
    u32 unkE8;
    u32 unkEC;
};
struct S12nObj004FFF90 {
    u8 pad0[0x30];
    S12nSub004FFF90 sub;
};
extern "C" void* D_00873A40;
extern "C" void* D_00873A80;
extern "C" void* D_00873AC0;
extern "C" u8 D_00899240[];
extern "C" u8 D_00899340[];
extern "C" u8 D_00899440[];
extern "C" void* func_005381A0(void* buf, s32 size, s32 count);
extern "C" void func_00538270(void* pkt, s32 idx, s32 reg, u64 val);

extern "C" void func_004FFF90(S12nObj004FFF90* self) {
    s32 n = 0;
    S12nSub004FFF90* p = &self->sub;
    s32 h = *(u16*)((u8*)self + 0x3C);
    s32 w = *(u16*)((u8*)self + 0x3A);
    s32 fw = *(u16*)((u8*)self + 0x40);
    s32 fh = *(u16*)((u8*)self + 0x42);

    D_00873A40 = func_005381A0(D_00899240, 0xE0, 0xD);
    func_00538270(D_00873A40, n++, 0x3F, 0);
    func_00538270(D_00873A40, n++, 0x45, (u8)(p->unk14 >= 2));
    func_00538270(D_00873A40, n++, 0x44, 0x6273041573621504ULL);
    func_00538270(D_00873A40, n++, 0x46, 1);
    func_00538270(D_00873A40, n++, 0x4C, p->unkE8 | ((u64)(fw / 64) << 16) | ((u64)p->unk14 << 24));
    func_00538270(D_00873A40, n++, 0x4E, p->unkEC | ((u64)p->unk16 << 24) | ((u64)1 << 32));
    func_00538270(D_00873A40, n++, 0x40, ((u64)(fw - 1) << 16) | ((u64)(fh - 1) << 48));
    func_00538270(D_00873A40, n++, 0x47, 0x30002);
    func_00538270(D_00873A40, n++, 0x42, 0x44);
    func_00538270(D_00873A40, n++, 0x1A, 0);
    func_00538270(D_00873A40, n++, 0x1B, 0x50);
    func_00538270(D_00873A40, n++, 0x01, 0x3F80000080808080ULL);
    func_00538270(D_00873A40, n++, 0x08, 0xA | ((u64)(w - 1) << 14) | ((u64)(h - 1) << 34));

    n = 0;
    D_00873A80 = func_005381A0(D_00899340, 0xE0, 0xD);
    func_00538270(D_00873A80, n++, 0x45, (u8)(p->unkE >= 2));
    func_00538270(D_00873A80, n++, 0x44, 0x6273041573621504ULL);
    func_00538270(D_00873A80, n++, 0x4C, p->unkE4 | ((u64)(w / 64) << 16) | ((u64)p->unkE << 24));
    func_00538270(D_00873A80, n++, 0x4E, p->unkEC | ((u64)p->unk16 << 24));
    func_00538270(D_00873A80, n++, 0x40, ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48));
    func_00538270(D_00873A80, n++, 0x47, 0x30002);
    func_00538270(D_00873A80, n++, 0x42, 0x44);
    func_00538270(D_00873A80, n++, 0x1A, 0);
    func_00538270(D_00873A80, n++, 0x1B, 0);

    s32 m = 0;
    D_00873AC0 = func_005381A0(D_00899440, 0xE0, 0xD);
    func_00538270(D_00873AC0, m++, 0x4D, p->unkE4 | ((u64)(w / 64) << 16) | ((u64)p->unkE << 24));
    func_00538270(D_00873AC0, m++, 0x4F, p->unkEC | ((u64)p->unk16 << 24));
    func_00538270(D_00873AC0, m++, 0x41, ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48));
    func_00538270(D_00873AC0, m++, 0x47, 0x5000D);
    func_00538270(D_00873AC0, m++, 0x48, 0x5000D);
    func_00538270(D_00873AC0, m++, 0x43, 0x44);
}
