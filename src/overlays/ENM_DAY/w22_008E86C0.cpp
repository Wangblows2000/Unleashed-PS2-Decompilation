/* w22: ENM_DAY 0x008E86C0. Lazily creates a 0x20-byte pooled object (func_00552A30 + constructor hkpSphereShape_Construct) at +0x9F4 and registers it with func_0023AD70 using a temporary CO_008D2510_008D3660. Roles TENTATIVE. */
#include "common.h"
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
struct W22Hdr { u8 unk0[4]; u16 unk4; };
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
    u8 unk20[0x9F4 - 0x20];
    void* unk9F4;
};
extern "C" u32 D_00872F58;
extern "C" u32 D_00873000;
extern "C" W22Hdr* func_00552A30(u32 g, s32 size, s32 tag);
extern "C" void* hkpSphereShape_Construct(void* p, f32 f);
extern "C" void func_0023AD20(void* self);
extern "C" void func_0023AD70(void* self, const CO_008D2510_008D3660& t, void* o, u32 g, s32 v);
extern "C" void func_0023B0A0(void* self, s32 a);
extern "C" void func_008E86C0(W22S* self, u32 a) {
    if (!self->unk9F4) {
        W22Hdr* p = func_00552A30(D_00872F58, 0x20, 0x26);
        p->unk4 = 0x20;
        void* r = p;
        if (p) r = hkpSphereShape_Construct(p, 0.96000004f);
        self->unk9F4 = r;
        func_0023AD20(self);
        {
            CO_008D2510_008D3660 t(a);
            func_0023AD70(self, t, self->unk9F4, D_00873000, self->unk_v24());
        }
        func_0023B0A0(self, 1);
    }
}
