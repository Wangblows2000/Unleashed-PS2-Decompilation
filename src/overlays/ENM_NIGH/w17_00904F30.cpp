/* w17: ENM_NIGH 0x00904F30, 204 bytes. Run three owner setup helpers, query the manager with a node value from a child lookup (the query object is destroyed), optionally call a state helper in one mode, pass a manager float to another helper and store a global word into a member before a final call; roles TENTATIVE. */
#include "common.h"
struct CD_000FD0C0 {
    u8 unk0[0x14];
    u32 unk14;
    u8 unk18[0x18];
    CD_000FD0C0(const CD_000FD0C0& o);
    ~CD_000FD0C0();
};
extern "C" {
extern void* D_008732BC;
extern s32 D_00977B18[];
void* func_001F7C90(s32 a, s32 b);
void* func_000FDA10(void* n, s32 i);
CD_000FD0C0 func_000FE1A0(void* n);
void func_001F7BD0(u8* o, s32 a, s32 b);
void func_009049E0(u8* o);
void func_00904B80(u8* o);
void func_002EEAB0(void* mgr, u32 v);
void func_008DEFC0(u8* o, s32 a);
u8* func_002EEAA0();
void func_00278A30(u8* o, f32 f);
void func_00905680(u8* o, s32 a);
}
extern "C" void func_00904F30(u8* self) {
    func_001F7BD0(self, 2, 0x10003E8);
    func_009049E0(self);
    func_00904B80(self);
    {
        CD_000FD0C0 t = func_000FE1A0(func_000FDA10(func_000FDA10(func_001F7C90(1, 0x1F), 4), 0));
        func_002EEAB0(D_008732BC, t.unk14);
    }
    if (*(s32*)(self + 0x9F0) == 1) func_008DEFC0(self, *(s32*)(self + 0xA14));
    func_00278A30(self, *(f32*)(func_002EEAA0() + 0x1C));
    s32 x = D_00977B18[0];
    *(s32*)(self + 0xA4C) = x;
    func_00905680(self, x);
}
