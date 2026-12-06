#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY();
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F94C0(CVector_ENM_DAY* p);
inline CVector_ENM_DAY::CVector_ENM_DAY() { func_001F94C0(this); }
struct Ent { u8 pad0[8]; f32 unk8; u8 padC[4]; };
struct Tab {
    Ent* p;
    u32 n;
    Ent* At(u32 i) {
        if (i < n) {
            return &p[i];
        }
        return 0;
    }
};
struct O923420 {
    u8 pad0[0x9A0];
    s32 unk9A0;
    s32 unk9A4;
    u8 pad9A8[0xA80 - 0x9A8];
    void* unkA80;
    u8 padA84[0xC80 - 0xA84];
    s32 unkC80;
    u8 padC84[0xC88 - 0xC84];
    s32 unkC88;
    s32 unkC8C;
    u8 padC90[0xCC4 - 0xC90];
    f32 unkCC4;
    u8 padCC8[0x1648 - 0xCC8];
    s32 unk1648;
    u8 pad164C[0x16FC - 0x164C];
    s32 unk16FC;
    u8 pad1700[0x1730 - 0x1700];
    u8 unk1730[0xC];
    Tab* unk173C;
    u8 pad1740[0x1798 - 0x1740];
    s32 unk1798;
    s32 unk179C;
};
extern "C" void func_00238560(void* a, CVector_ENM_DAY* v, f32 f);
extern "C" f32 func_00238880(void* a, CVector_ENM_DAY* v, f32 f, f32 g);
extern "C" void func_002384D0(void* a, f32 f);
extern "C" CVector_ENM_DAY func_00920F40(O923420* self);
extern "C" s32 func_00920120(O923420* self, s32 n);
extern "C" void func_00922C80(O923420* self);
extern "C" void func_00921A40(O923420* self, f32 f);
extern "C" void func_00926350(O923420* self, s32 n);
extern "C" void func_00921550(O923420* self);
extern "C" f32 SetObjectCharacter_vfunc01(O923420* self);
extern "C" void func_0091D600(O923420* self);
extern "C" s32 func_00927080(void* p);
extern "C" s32 func_00927040(void* p);
extern "C" void func_009270A0(void* p);
extern "C" s32 func_0091F6D0(O923420* self, s32 a);
inline Ent* GetEnt(O923420* self, u32 i) {
    if (self->unk179C < self->unk1798) {
        int j = self->unk179C << 3;
        Tab* t = (Tab*)(j + (int)self->unk173C);
        if (i < t->n) {
            return &t->p[i];
        }
    }
    return 0;
}
inline s32 Next(O923420* self) {
    if (func_00927080(self->unk1730)) {
        if (func_0091F6D0(self, func_00927040(self->unk1730))) {
            return 1;
        }
        func_009270A0(self->unk1730);
        return 0;
    }
    return 0;
}
extern "C" void func_00923420(O923420* self) {
    CVector_ENM_DAY v;
    func_00238560(self->unkA80, &v, 0.0f);
    f32 lim;
    if (self->unk9A0 >= 0) {
        lim = GetEnt(self, self->unk9A0)->unk8;
    } else {
        lim = 0.0f;
    }
    f32 d = func_00238880(self->unkA80, &func_00920F40(self), 30.0f, 1.0f);
    func_002384D0(self->unkA80, d);
    if (d > lim) {
        s32 r = func_00920120(self, (s32)d);
        if (self->unkC8C) {
            func_00922C80(self);
            return;
        }
        if (self->unkC88) {
            func_00921A40(self, 0.0f);
            return;
        }
        if (r) {
            self->unkC80 = 1;
            self->unk1648 = 1;
            self->unk16FC = 1;
            if (self->unk9A4) {
                func_00926350(self, 2);
                *(s32*)GetEnt(self, self->unk9A0) = 0;
            } else {
                func_00921550(self);
                func_00921A40(self, 30.0f * SetObjectCharacter_vfunc01(self));
                func_0091D600(self);
                self->unkCC4 = 60.0f;
                func_00926350(self, 7);
            }
        } else {
            self->unk9A4 = 0;
            self->unk9A0 = -1;
            if (!Next(self)) {
                func_00922C80(self);
            }
        }
    }
}
