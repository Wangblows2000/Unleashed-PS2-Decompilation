#include "common.h"
extern u8 D_007C2DD0[]; extern u8 D_007C2DC0[];
extern "C" void* func_00164070(void);
extern "C" u8 func_001856C0(void* a, s32 b);
extern "C" void func_0016E2C0(void* a, s32 b);
extern "C" void func_00185AB0(void* a, f32 f);
extern "C" void func_001871A0(void* a, f32 f);
extern "C" void func_001832D0(void* a, void* b);
extern "C" void func_00184130(void* a, void* b);
extern "C" void func_001859B0(void* a, void* b);
extern "C" void func_001B7B70(void* a, s32 b);
extern "C" void CSonicStateJumpSelector_vfunc04(u8* self) {
    void* o = func_00164070();
    if (func_001856C0(o, 0x20)) return;
    func_0016E2C0(o, 0x83);
    func_00185AB0(o, -1.0f);
    func_001871A0(o, -1.0f);
    func_001832D0(o, D_007C2DD0);
    *(s32*)(self + 0x7C) = 2;
    self[0xC5] = func_001856C0(o, 0x14);
    func_00184130(o, D_007C2DC0);
    func_001859B0(o, self + 0x90);
    *(s32*)(self + 0x70) = 0;
    *(s32*)(self + 0x74) = 0;
    *(s32*)(self + 0x78) = 0;
    *(s32*)(self + 0x80) = 0;
    self[0xC7] = 0;
    self[0xC6] = 0;
    func_001B7B70(self, 0);
}
/* CSonicStateJumpSelector_vfunc04 was func_001B7190 (address 0x001B7190); evidence: analysis/naming/names.csv */
