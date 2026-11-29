#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() { func_001F94C0(this); }
    virtual ~C_008621F8() {}
};
extern "C" s32 func_00680488();
extern "C" C_008621F8 func_001FA620(void* m, const C_008621F8& v);
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
extern "C" C_008621F8 func_001F9D00(void* m);
extern "C" C_008621F8 func_001F9C80(void* m);
extern "C" C_008621F8 func_008CF250(const C_008621F8& v, f32 s);
extern "C" C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_008D0AE0(const C_008621F8* a, const C_008621F8* b);
extern "C" C_008621F8 func_001F93C0(const C_008621F8* v);
extern "C" void func_001F94D0(C_008621F8* v, f32 s);
extern "C" f32 func_001F93A0(const C_008621F8* v);
struct E8DC760 {
    u8 state;
    u8 pad1[3];
    s32 unk4;
    f32 radius;
    u8 padC[4];
    C_008621F8 unk10;
    C_008621F8 unk20;
    C_008621F8 unk30;
    f32 unk40;
    f32 unk44;
};
extern "C" void func_008DC760(E8DC760* self, void* m) {
    C_008621F8 a;
    C_008621F8 b;
    a.x = 0.1f * (f32)(func_00680488() % 5 - 2);
    a.y = 0.1f * (f32)(func_00680488() % 5 - 2);
    a.z = 0.1f * (f32)(func_00680488() % 5 - 2);
    func_008CF260(&a, func_001FA620(m, a));
    func_008CF260(&b, func_008D0870(func_008D0870(func_001F9D00(m), func_008CF250(func_001F9C80(m), self->radius)), a));
    func_008CF260(&self->unk10, func_001F9D00(m));
    func_008CF260(&self->unk20, self->unk10);
    func_008CF260(&self->unk30, func_008CF250(func_001F93C0(&func_008D0AE0(&b, &self->unk10)), 0.05f * (f32)(func_00680488() % 5 + 1)));
    func_001F94D0(&self->unk30, 1.5f);
    if (func_001F93A0(&self->unk30) <= 0.0f) {
        func_008CF260(&self->unk30, func_008CF250(func_001F9C80(m), 0.1f));
    }
    self->unk4 = 0;
    self->unk40 = 1.0f;
    self->unk44 = 0.001f;
}
