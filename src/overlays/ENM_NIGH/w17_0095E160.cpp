/* w17: ENM_NIGH 0x0095E160, 192 bytes. Chain three helpers over two stack buffers, allocate a small object from a global pool and tag it, wrap it with a helper using 0.5, then register and start the result in the owner's block at +0xCF0 with a callback pair; roles TENTATIVE. */
#include "common.h"
extern "C" void* D_00872F58;
extern "C" u8 D_00980C58[];
extern "C" u8 D_00980C60[];
extern "C" void* func_001FE690(void* b);
extern "C" void* Bitset128_ConstructWithBit(void* b, s32 n);
extern "C" void* func_001FEE70(void* a, void* b);
extern "C" u8* func_00552A30(void* pool, s32 a, s32 b);
extern "C" void* hkpSphereShape_Construct(void* p, f32 f);
extern "C" void func_002F70D0(void* d, void* a, void* b, void* c);
extern "C" void func_002F72F0(void* d, s32 a, void* o);
extern "C" void func_002F7280(void* d, void* a, void* b);
extern "C" void func_0095E160(u8* self) {
    u8 b1[16];
    u8 b2[16];
    void* s0 = func_001FE690(b1);
    s0 = func_001FEE70(s0, Bitset128_ConstructWithBit(b2, 0x10));
    u8* p = func_00552A30(D_00872F58, 0x20, 0x26);
    *(u16*)(p + 4) = 0x20;
    void* r = p;
    if (p) r = hkpSphereShape_Construct(p, 0.5f);
    func_002F70D0(self + 0xCF0, D_00980C58, r, s0);
    func_002F72F0(self + 0xCF0, 0, self);
    func_002F7280(self + 0xCF0, *(void**)(self + 0x594), D_00980C60);
    *(s32*)(self + 0xA50) = 0;
}
