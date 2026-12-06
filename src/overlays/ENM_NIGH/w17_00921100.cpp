/* w17: ENM_NIGH 0x00921100, 228 bytes. Chain three helpers over stack buffers, build two four-float blocks from globals, allocate and tag a small object from a global pool, wrap it with a helper over the two blocks, then register and start the result in the owner's block at +0xB40; roles TENTATIVE. */
#include "common.h"
struct W17Q { f32 a, b, c, d; };
extern "C" f32 D_008705D0;
extern "C" f32 D_008702E8;
extern "C" f32 D_008705DC;
extern "C" void* D_00872F58;
extern "C" u8 D_0097AB60[];
extern "C" void* func_001FE690(void* b);
extern "C" void* func_001FECE0(void* b, s32 a, s32 c, s32 d, s32 e, s32 f);
extern "C" void* func_001FEE70(void* a, void* b);
extern "C" u8* func_00552A30(void* pool, s32 a, s32 b);
extern "C" void* hkpCapsuleShape_Construct(void* p, W17Q* a, W17Q* b, f32 f);
extern "C" void func_002F7090(void* d, void* a, void* b, void* c);
extern "C" void func_002F72F0(void* d, s32 a, void* o);
extern "C" void func_00921100(u8* self) {
    W17Q q1;
    W17Q q2;
    u8 b1[16];
    u8 b2[16];
    void* s0 = func_001FE690(b1);
    s0 = func_001FEE70(s0, func_001FECE0(b2, 0xB, 0xF, 7, 8, 0x1B));
    q1.b = D_008705D0;
    q1.a = 0.0f; q1.c = 0.0f; q1.d = 0.0f;
    q2.b = D_008702E8;
    q2.a = 0.0f; q2.c = 0.0f; q2.d = 0.0f;
    u8* p = func_00552A30(D_00872F58, 0x40, 0x26);
    *(u16*)(p + 4) = 0x40;
    void* r = p;
    if (p) r = hkpCapsuleShape_Construct(p, &q1, &q2, D_008705DC);
    func_002F7090(self + 0xB40, D_0097AB60, r, s0);
    func_002F72F0(self + 0xB40, 0, self);
}
