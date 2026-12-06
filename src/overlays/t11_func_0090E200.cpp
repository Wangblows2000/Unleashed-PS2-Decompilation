#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct V4_0090E200 { f32 x, y, z, w; };
class UnkVirt_0090E200 {
public:
    u8 pad0[4];
    u16 flags;
    u8 pad6[0x1C - 6];
    void flags_or() { flags |= 1; }
    virtual void v0();
    virtual f32 v1();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23();
    virtual void* v24();
};
class O_0090E200 : public UnkVirt_0090E200 {
public:
    u8 pad20[0xD0 - 0x20];
    void* pD0;
    u8 padD4[0x4D0 - 0xD4];
    u8 u4D0[0x9A0 - 0x4D0];
    s32 i9A0;
    u8 pad9A4[0x9B8 - 0x9A4];
    void* p9B8;
    f32 f9BC;
    u8 pad9C0[0x9C4 - 0x9C0];
    u8 u9C4[4];
};
struct G_0090E200 { u8 pad[0x168]; f32 f168; };
extern "C" G_0090E200* D_00872F48;
extern "C" void func_0023B040(O_0090E200* self, void* p, void* q);
extern "C" CVector_ENM_DAY func_00214E20(void* p);
extern "C" void func_00278B40(O_0090E200* self, const CVector_ENM_DAY& v);
extern "C" V4_0090E200 func_00214EA0(void* p);
extern "C" void func_00278BB0(O_0090E200* self, const V4_0090E200& q);
extern "C" void func_00279180(O_0090E200* self);
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
extern "C" void func_00388EA0(void* p, const CVector_ENM_DAY& v);
extern "C" void func_0090E200(O_0090E200* self) {
    func_0023B040(self, self->p9B8, self->u4D0);
    if (self->i9A0 == 0) {
        func_00278B40(self, func_00214E20(self->pD0));
        func_00278BB0(self, func_00214EA0(self->pD0));
        func_00279180(self);
        self->f9BC -= self->v1();
        if (self->f9BC <= 0.0f) {
            self->flags_or();
        }
    }
    {
        CVector_ENM_DAY pos = func_001F9D00(self->v24());
        func_00388EA0(self->u9C4, pos);
    }
    f32 lim = D_00872F48->f168;
    if (func_001F9D00(self->u4D0).y < lim) {
        self->flags_or();
    }
}
