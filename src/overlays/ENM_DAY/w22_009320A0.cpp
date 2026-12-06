/* w22: ENM_DAY 0x009320A0. Lazily creates a 0x40-byte pooled object (func_00552A30 + constructor hkpCapsuleShape_Construct over two four-float blocks) at +0xA78 and registers it with func_0023AD70 using a temporary CO_008D2510_008D3660 built from a global word; then func_0023B0A0(this, 1). Roles TENTATIVE. */
#include "common.h"
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
struct W22Hdr { u8 unk0[4]; u16 unk4; };
struct W22Q { f32 x, y, z, w; };
struct W22Base { u8 unk0[0x1C]; };
struct W22S : W22Base {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    virtual void unk_v13();
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19();
    virtual void unk_v20();
    virtual void unk_v21();
    virtual void unk_v22();
    virtual void unk_v23();
    virtual s32 unk_v24();
    u8 unk20[0xA78 - 0x20];
    void* unkA78;
};
extern "C" u32 D_00872F58;
extern "C" u32 D_00873000;
extern "C" u32 D_00946050[];
extern "C" W22Hdr* func_00552A30(u32 g, s32 size, s32 tag);
extern "C" void* hkpCapsuleShape_Construct(void* p, W22Q* a, W22Q* b, f32 f);
extern "C" void func_0023AD20(void* self);
extern "C" s32 func_0023AD70(void* self, const CO_008D2510_008D3660& t, void* o, u32 g, s32 v);
extern "C" void func_0023B0A0(void* self, s32 a);
extern "C" void func_009320A0(W22S* self) {
    if (!self->unkA78) {
        W22Q q1;
        W22Q q2;
        q1.x = 0.0f; q1.y = 1.6500001f; q1.z = 0.0f; q1.w = 0.0f;
        q2.x = 0.0f; q2.y = 1.045f; q2.z = 0.0f; q2.w = 0.0f;
        W22Hdr* p = func_00552A30(D_00872F58, 0x40, 0x26);
        p->unk4 = 0x40;
        void* r = p;
        if (p) r = hkpCapsuleShape_Construct(p, &q1, &q2, 0.8f);
        self->unkA78 = r;
        func_0023AD20(self);
        {
            CO_008D2510_008D3660 t(D_00946050[0]);
            func_0023AD70(self, t, self->unkA78, D_00873000, self->unk_v24());
        }
        func_0023B0A0(self, 1);
    }
}
