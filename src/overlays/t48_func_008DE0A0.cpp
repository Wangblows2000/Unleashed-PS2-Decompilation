#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY();
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F94C0(CVector_ENM_DAY* p);
inline CVector_ENM_DAY::CVector_ENM_DAY() { func_001F94C0(this); }
struct M4 { u8 b[0x40]; };
struct Ent {
    u8 on;
    u8 idx;
    u8 pad2[6];
    f32 f8;
    u8 padC[0x50 - 0xC];
    void func_008DC760(void* p);
};
typedef void (Ent::*PM)(void* p);
class UnkV_008DE0A0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 a);
};
struct Pose { u8 pad0[0x10]; f32 f10; u8 pad14[0x30 - 0x14]; f32 x, y, z, w; };
struct O8DE0A0 {
    u8 pad0[0xC0];
    u8 unkC0[0x1A0 - 0xC0];
    s32 unk1A0;
    u8 pad1A4[0x1F4 - 0x1A4];
    Pose* unk1F4;
    Pose* unk1F8;
    u8 pad1FC[0x204 - 0x1FC];
    f32 unk204;
    u8 pad208[0x220 - 0x208];
    Ent ents[48];
    u8 unk1120[0x10];
};
extern "C" s32 D_00873020;
extern "C" s32 D_00872FBC;
extern "C" s32 D_00872F94;
extern "C" UnkV_008DE0A0* func_001090D0(O8DE0A0* self, s32 a);
extern "C" UnkV_008DE0A0* func_00109540(O8DE0A0* self, s32 a);
extern "C" s32 func_008DDC90(O8DE0A0* self, f32* a, void* b);
extern "C" M4 func_001F9E20(void* p);
extern "C" CVector_ENM_DAY func_008D5DE0(const M4& m, const void* v);
extern "C" CVector_ENM_DAY func_008CF260(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" f32 func_001F93A0(const CVector_ENM_DAY* v);
inline void SetPose(Pose* p, f32 h) {
    p->x = 0.0f;
    p->y = h;
    p->z = 0.0f;
    p->w = 0.0f;
    p->w = p->f10;
}
inline void Spawn(O8DE0A0* self) {
    s32 i = 0;
    goto test;
body:
    {
        Ent* e = &self->ents[i];
        s32 b = e->on != 0;
        if (!b) {
            f32 h = self->unk204;
            if (h > 0.0f) {
                s32 k = self->unk1A0;
                PM tab[2] = { &Ent::func_008DC760, &Ent::func_008DC760 };
                e->idx = k;
                e->f8 = h;
                e->on = 1;
                (e->*tab[k])(self->unkC0);
                return;
            }
        }
    }
    i++;
test:
    if (i < 48) goto body;
}
extern "C" void func_008DE0A0(O8DE0A0* self) {
    func_001090D0(self, 0)->v3(D_00873020);
    func_00109540(self, 0)->v3(D_00872FBC);
    if (func_008DDC90(self, &self->unk204, self->unk1120)) {
        CVector_ENM_DAY v;
        func_008CF260(v, func_008D5DE0(func_001F9E20(self->unkC0), self->unk1120));
        v.y = 0.0f;
        if (self->unk204 < 0.3f && func_001F93A0(&v) < 0.2f) {
            func_001090D0(self, 0)->v3(D_00872F94);
            func_00109540(self, 0)->v3(D_00872F94);
        } else {
            goto spawn;
        }
        goto done;
    }
spawn:
    Spawn(self);
done:
    SetPose(self->unk1F4, self->unk204);
    SetPose(self->unk1F8, self->unk204);
}
