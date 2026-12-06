#include "common.h"
struct V92A6F0 { f32 x, y, z, w; V92A6F0(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" void* D_00872F58;
extern "C" u8* func_00552A30(void* heap, u32 n, s32 tag);
struct CC_CVector_50 { u8 raw[0x90]; CC_CVector_50(); };
struct CC_hkpCapsuleShape {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x40 - 6];
    static void* operator new(unsigned int n) {
        u8* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)(p + 4) = n;
        return p;
    }
    CC_hkpCapsuleShape(const V92A6F0& b, const V92A6F0& a, f32 k);
};
struct O92A6F0 {
    u8 pad0[0x594];
    CC_hkpCapsuleShape* unk594;
    CC_CVector_50* unk598;
    s32 unk59C;
    u8 pad5A0[4];
    s32 unk5A4;
    u8 pad5A8[0x5B0 - 0x5A8];
    s32 unk5B0;
};
extern "C" void func_002F7090(CC_CVector_50* p, s32 a, CC_hkpCapsuleShape* b, s32 c);
extern "C" void func_002F7280(CC_CVector_50* p, void* a, s32 b);
extern "C" void func_0092A6F0(O92A6F0* self, void* arg) {
    self->unk598 = new CC_CVector_50();
    V92A6F0 b(0.0f, 0.0f, 1.6f, 0.0f);
    V92A6F0 a(0.0f, 0.0f, -1.0f, 0.0f);
    self->unk594 = new CC_hkpCapsuleShape(b, a, 0.7f);
    func_002F7090(self->unk598, self->unk59C, self->unk594, self->unk5B0);
    func_002F7280(self->unk598, arg, self->unk59C);
    self->unk5A4 = 1;
}
