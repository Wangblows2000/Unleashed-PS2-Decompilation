// near miss: 9/38, new result coalesced into a0; original keeps it in a1 (4 bytes shorter)
#include "common.h"
struct E { f32 r; char pad[0x18]; };
extern void* D_00872F58;
extern "C" E D_007F2E98[];
extern "C" void* func_00552A30(void* h, u32 sz, s32 tag);
struct CC_hkpSphereShape {
    char p0[0x10];
    s32 m10;
    char p14[0xC];
    CC_hkpSphereShape(f32 r);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
extern "C" void func_001091E0(void* s);
extern "C" void* func_00109540(void* s, int i);
extern "C" void func_001FE260(void* a, void* b);
struct S { char pad[0xC0]; char mC0[0xB0]; s32 idx; CC_hkpSphereShape* shape; };
extern "C" void func_003CEC80(S* s) {
    s->shape = new CC_hkpSphereShape(D_007F2E98[s->idx].r);
    func_001091E0(s);
    func_001FE260(func_00109540(s, 0), s->mC0);
    s->shape->m10 = 0;
}
