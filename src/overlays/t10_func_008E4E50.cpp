/* t10: ENM_NIGH 0x008E4E50, 300 bytes. Enter-state setup: run owner setup helpers, query the manager with a node value from a child lookup (the query object is destroyed), optionally call a state helper in modes 1 and 3, apply a manager float, compute a value from two fields, reset a vector, run a pose helper and store a global word into a member before a final call; roles TENTATIVE. */
#include "common.h"
struct CD_000FD0C0 {
    u8 unk0[0x14];
    u32 unk14;
    u8 unk18[0x18];
    CD_000FD0C0(const CD_000FD0C0& o);
    ~CD_000FD0C0();
};
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" {
extern void* D_008732BC;
extern s32 D_00974928[];
extern u8 D_007C2DD0[];
void* func_001F7C90(s32 a, s32 b);
void* func_000FDA10(void* n, s32 i);
CD_000FD0C0 func_000FE1A0(void* n);
void func_001F7BD0(u8* o, s32 a, s32 b);
void func_008E4840(u8* o);
void func_008E49E0(u8* o);
void func_002EEC60(void* mgr, u32 v);
void func_008DEFC0(u8* o, s32 a);
u8* func_002EEC50();
void func_00278A30(u8* o, f32 f);
f32 func_008E0170(u8* o, f32 a, f32 b);
CVector_ENM_NIGH func_008D0250(void* a, void* b);
void func_00278400(u8* o, u8* p, void* a, void* b, f32 f);
void func_008E5A70(u8* o, s32 a);
}
extern "C" void func_008E4E50(u8* self) {
    func_001F7BD0(self, 2, 0x10003E8);
    func_008E4840(self);
    func_008E49E0(self);
    func_002EEC60(D_008732BC, func_000FE1A0(func_000FDA10(func_000FDA10(func_001F7C90(1, 0x20), 4), 0)).unk14);
    if (*(s32*)(self + 0x9F0) == 1 || *(s32*)(self + 0x9F0) == 3) func_008DEFC0(self, *(s32*)(self + 0xA14));
    func_00278A30(self, *(f32*)(func_002EEC50() + 0x28));
    *(f32*)(self + 0xC84) = func_008E0170(self, *(f32*)(self + 0xA00), *(f32*)(self + 0xA04));
    *(f32*)(self + 0xC88) = *(f32*)(self + 0xA10);
    {
        CVector_ENM_NIGH r = func_008D0250(self + 0xCF0, D_007C2DD0);
    }
    func_00278400(self, self, self + 0x520, self + 0x530, *(f32*)(self + 0x9FC));
    s32 x = D_00974928[0];
    *(s32*)(self + 0xA4C) = x;
    func_008E5A70(self, x);
}
