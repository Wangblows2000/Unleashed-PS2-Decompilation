/* w17: ENM_NIGH 0x00910700, 192 bytes. Look up two child nodes of a node, query a manager with each node's value through two different helpers, clear a member, copy a manager field into another member; both query objects are destroyed; roles TENTATIVE. */
#include "common.h"
struct CD_000FD0C0 {
    u8 unk0[0x14];
    u32 unk14;
    u8 unk18[0x18];
    CD_000FD0C0(const CD_000FD0C0& o);
    ~CD_000FD0C0();
};
struct W17Mgr { u8 pad[0xC8]; s32 f; };
extern "C" {
extern W17Mgr* D_008732BC;
void* func_001F7C90(s32 a, s32 b);
void* func_000FDA10(void* n, s32 i);
CD_000FD0C0 func_000FE1A0(void* n);
void func_002EF160(void* mgr, u32 v);
void func_002EEFC0(void* mgr, u32 v);
}
extern "C" void func_00910700(u8* self) {
    void* s = func_001F7C90(1, 0x22);
    CD_000FD0C0 a = func_000FE1A0(func_000FDA10(func_000FDA10(s, 4), 0));
    func_002EF160(D_008732BC, a.unk14);
    CD_000FD0C0 b = func_000FE1A0(func_000FDA10(func_000FDA10(s, 4), 1));
    func_002EEFC0(D_008732BC, b.unk14);
    *(s32*)(self + 0xCF0) = 0;
    *(s32*)(self + 0xCF4) = D_008732BC->f;
}
