#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M9245C0 { f32 m[16]; };
class UnkVirt_009245C0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
};
struct O9245C0 : UnkVirt_009245C0 {
    u8 pad20[0xCC - 0x20];
    f32 fCC;
    u8 padD0[0x594 - 0xD0];
    void* p594;
    u8 pad598[0x9A8 - 0x598];
    s32 i9A8;
    u8 pad9AC[0x9D0 - 0x9AC];
    f32 f9D0;
    u8 pad9D4[0x9F0 - 0x9D4];
    f32 f9F0;
    f32 f9F4;
    u8 pad9F8[0xC80 - 0x9F8];
    s32 iC80;
    u8 padC84[0xC8C - 0xC84];
    s32 iC8C;
    u8 padC90[0xCC0 - 0xC90];
    s32 iCC0;
    f32 fCC4;
    f32 fCC8;
    u8 padCCC[0xCD4 - 0xCCC];
    f32 fCD4;
    u8 padCD8[0x16B4 - 0xCD8];
    f32 f16B4;
    u8 pad16B8[0x16C4 - 0x16B8];
    f32 f16C4;
    u8 pad16C8[0x16D4 - 0x16C8];
    f32 f16D4;
    u8 pad16D8[0x1730 - 0x16D8];
    u8 v1730[4];
};
extern "C" {
extern u32 D_0093C050[];
f32 SetObjectCharacter_vfunc01(void* o);
void func_0039CCF0(void* p, u32 a, M9245C0* m, s32 b);
void func_0039C9E0(void* p, s32 a, s32 b, s32 c, f32 f);
s32 func_009270E0(void* q);
s32 func_00927080(void* q);
s32 func_00927040(void* q);
s32 func_0091F6D0(O9245C0* o, s32 a);
void func_009270A0(void* q);
void func_00922790(O9245C0* o);
void func_00921A40(O9245C0* o, f32 f);
void func_00926350(O9245C0* o, s32 a);
CVector_ENM_DAY func_001F9D00(const M9245C0& m);
}
inline s32 try9245C0(O9245C0* self) {
    if (func_00927080(self->v1730)) {
        if (func_0091F6D0(self, func_00927040(self->v1730))) return 1;
        func_009270A0(self->v1730);
    }
    return 0;
}
extern "C" void func_009245C0(O9245C0* self) {
    self->f9D0 = self->f9D0 - SetObjectCharacter_vfunc01(self);
    self->iCC0 = 0;
    self->fCC8 = self->f9F0;
    M9245C0 m;
    func_0039CCF0(self->p594, D_0093C050[0], &m, 0);
    switch (self->i9A8) {
    case 0:
        self->fCC4 = self->fCD4;
        if (self->f9D0 <= 0.0f) {
            if (self->p594) {
                func_0039C9E0(self->p594, 9, 0, 0, 1.0f);
                self->fCC = 1.0f;
            }
            self->i9A8++;
        }
        break;
    default:
        if (self->v28() || !self->iC80) {
            if (self->iC8C || func_009270E0(self->v1730) || !try9245C0(self)) {
                func_00922790(self);
            } else {
                func_00921A40(self, 30.0f * SetObjectCharacter_vfunc01(self));
                if (self->f16B4 - self->f16C4 <= 2.0f) {
                    self->f16D4 = self->f16D4 - 4.0f;
                }
                func_00926350(self, 6);
            }
        } else {
            f32 d = func_001F9D00(m).y - self->f9F4;
            f32 inc = 0.1f;
            if (d > 0.0f) {
                inc += 2.0f * d;
            }
            self->fCC4 += inc;
        }
        break;
    }
    self->f9F4 = func_001F9D00(m).y;
}
