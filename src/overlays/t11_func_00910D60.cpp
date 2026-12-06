#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
class UnkVirt_00910D60 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(f32 f);
};
struct O_00910D60 {
    u8 pad0[0x4D0];
    u8 u4D0[0x520 - 0x4D0];
    u8 u520[0x594 - 0x520];
    UnkVirt_00910D60* p594;
    u8 pad598[0xA9C - 0x598];
    u8 uA9C[0xAA8 - 0xA9C];
    f32 fAA8;
    f32 fAAC;
    u8 uAB0[0xD00 - 0xAB0];
    CVector_ENM_DAY vD00;
    f32 fD10;
    u8 uD14[4];
};
extern "C" void func_009110E0(O_00910D60* self);
extern "C" void func_00911E70(O_00910D60* self);
extern "C" void func_00912180(O_00910D60* self);
extern "C" void func_00912700(O_00910D60* self, CVector_ENM_DAY v, f32 f);
extern "C" void func_00279180(O_00910D60* self);
extern "C" void func_0023B010(O_00910D60* self, void* m);
extern "C" void func_00912340(O_00910D60* self);
extern "C" s32 func_0039CC40(void* p);
extern "C" void func_0029BE40(void* p, s32 a, f32 f);
extern "C" void func_00388EA0(void* p, void* q);
extern "C" void func_002F39E0(void* p, void* q);
extern "C" void func_00910D60(O_00910D60* self) {
    func_009110E0(self);
    func_00911E70(self);
    func_00912180(self);
    func_00912700(self, self->vD00, self->fD10);
    func_00279180(self);
    func_0023B010(self, self->u4D0);
    if (self->p594) {
        self->p594->v11(self->fAAC * (self->fAA8 / 2.0f));
    }
    func_00912340(self);
    UnkVirt_00910D60* p = self->p594;
    if (p) {
        func_0029BE40(self->uAB0, func_0039CC40(p), 1.0f + *(f32*)((u8*)p + 0x110));
    }
    func_00388EA0(self->uD14, self->u520);
    func_002F39E0(self->uA9C, self->u4D0);
}
