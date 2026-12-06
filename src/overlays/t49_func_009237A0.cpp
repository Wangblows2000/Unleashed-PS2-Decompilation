#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    void Set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_DAY() {}
};
struct O9237A0 {
    u8 pad0[0xCC];
    f32 fCC;
    u8 padD0[0x594 - 0xD0];
    void* p594;
    u8 pad598[0x9A8 - 0x598];
    s32 i9A8;
    u8 pad9AC[4];
    CVector_ENM_DAY v9B0;
    CVector_ENM_DAY v9C0;
    f32 t9D0;
    f32 t9D4;
    u8 pad9D8[0xA78 - 0x9D8];
    f32 fA78;
    f32 fA7C;
    void* pA80;
    u8 padA84[0xC84 - 0xA84];
    s32 iC84;
    u8 padC88[0xC94 - 0xC88];
    s32 iC94;
    u8 padC98[0xCA0 - 0xC98];
    CVector_ENM_DAY vCA0;
    u8 padCB0[0x10];
    CVector_ENM_DAY vCC0;
    u8 padCD0[0xD10 - 0xCD0];
    f32 fD10;
    f32 fD14;
    f32 fD18;
};
extern "C" f32 SetObjectCharacter_vfunc01();
extern "C" void func_00238480(void* p, CVector_ENM_DAY* v);
extern "C" CVector_ENM_DAY func_0091FAB0(O9237A0* self, CVector_ENM_DAY a, CVector_ENM_DAY b);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void func_00278B40(O9237A0* self, const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" void func_0091FE20(O9237A0* self, CVector_ENM_DAY v, f32 f);
extern "C" void func_0039C9E0(void* p, s32 a, s32 b, s32 c, f32 f);
extern "C" f32 func_001EC4E0(f32 f);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 s);
extern "C" CVector_ENM_DAY func_008E4F30(const CVector_ENM_DAY& v, f32 s);
extern "C" f32 func_00518920(s32 a);
extern "C" void func_0091D600(O9237A0* self);
extern "C" void func_00926350(O9237A0* self, s32 s);
extern "C" s32 func_009237A0(O9237A0* self) {
    f32 prev = self->t9D0;
    self->t9D0 += SetObjectCharacter_vfunc01();
    switch (self->i9A8) {
    case 0:
        if (!(self->t9D0 < self->t9D4)) {
            self->iC84 = 1;
            self->iC94 = 0;
            self->fD10 = 1.0f;
            self->fD14 = 1.0f;
            self->fD18 = 1.0f;
            self->v9B0.Set(0.0f, 2.0f + self->fA78, 30.0f);
            self->v9C0.Set(0.0f, 2.0f + self->fA78, -self->fA7C);
            CVector_ENM_DAY a;
            func_00238480(self->pA80, &a);
            func_00278B40(self, func_008D0870(a, func_0091FAB0(self, self->v9B0, CVector_ENM_DAY(0.0f, 1.0f, 0.0f))));
            func_008CF260(&self->vCC0, self->v9B0);
            func_0091FE20(self, self->vCA0, 180.0f);
            if (self->p594) {
                func_0039C9E0(self->p594, 7, 1, 0, 0.2f);
                self->fCC = 1.0f;
            }
            self->t9D0 = 0.0f;
            self->t9D4 = func_001EC4E0(180.0f);
            self->i9A8++;
        }
        break;
    default:
        func_008CF260(&self->vCC0, func_008D0870(func_008E4F30(func_008CF250(func_008D0AE0(&self->v9C0, &self->v9B0), prev), self->t9D4), self->v9B0));
        self->vCC0.y = self->vCC0.y - 3.0f * func_00518920((s32)(182.04445f * (180.0f * (self->t9D4 - self->t9D0) / self->t9D4)));
        if (!(self->t9D0 < self->t9D4)) {
            func_0091D600(self);
            func_00926350(self, 3);
        }
        return 0;
    }
    return 1;
}
