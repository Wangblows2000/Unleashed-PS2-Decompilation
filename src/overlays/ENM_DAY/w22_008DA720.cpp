/* w22: ENM_DAY 0x008DA720. Creates a 0x40-byte pooled object (func_00552A30 + constructor hkpCapsuleShape_Construct over two four-float blocks) at +0xF4C, registers it with func_0023AD70 (temporary CO_008D2510_008D3660 from a data address), calls func_0023B0A0(this, 1) and chains two name assignments into +0xF50/+0xF60. Roles TENTATIVE. */
#include "common.h"
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
struct CVector_ENM_DAY {
    u32 unk0[3];
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct W22Hdr { u8 unk0[4]; u16 unk4; };
struct W22Q { f32 x, y, z, w; };
struct W22S { u8 unk0[0x4D0]; u8 unk4D0[16]; u8 unk4E0[0xF4C - 0x4E0]; void* unkF4C; u8 unkF50[16]; u8 unkF60[16]; };
extern "C" u32 D_00872F58;
extern "C" u32 D_00872FCC;
extern "C" u8 D_0093D130[];
extern "C" W22Hdr* func_00552A30(u32 g, s32 size, s32 tag);
extern "C" void* hkpCapsuleShape_Construct(void* p, W22Q* a, W22Q* b, f32 f);
extern "C" void func_0023AD20(void* self);
extern "C" s32 func_0023AD70(void* self, const CO_008D2510_008D3660& t, void* o, u32 g, void* v);
extern "C" void func_0023B0A0(void* self, s32 a);
extern "C" CVector_ENM_DAY EnemyShotBase_GetTargetPositionRaised(void* self);
extern "C" CVector_ENM_DAY func_008CF260(void* dst, const CVector_ENM_DAY& src);
extern "C" void func_008DA720(W22S* self) {
    func_0023AD20(self);
    W22Q q2;
    W22Q q1;
    W22Hdr* p = func_00552A30(D_00872F58, 0x40, 0x26);
    p->unk4 = 0x40;
    void* r = p;
    if (p) {
        q2.x = 0.0f; q2.y = 0.8f; q2.z = 0.0f; q2.w = 0.0f;
        q1.x = 0.0f; q1.y = 0.0f; q1.z = 0.0f; q1.w = 0.0f;
        r = hkpCapsuleShape_Construct(p, &q1, &q2, 0.4f);
    }
    self->unkF4C = r;
    u32 g = D_00872FCC;
    {
        CO_008D2510_008D3660 t((u32)D_0093D130);
        func_0023AD70(self, t, self->unkF4C, g, self->unk4D0);
    }
    func_0023B0A0(self, 1);
    func_008CF260(self->unkF50, func_008CF260(self->unkF60, EnemyShotBase_GetTargetPositionRaised(self)));
}
