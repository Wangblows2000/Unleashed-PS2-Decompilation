#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    virtual ~C_008621F8() {}
};
extern "C" void func_001F92E0(C_008621F8* d, const C_008621F8* s);
extern "C" C_008621F8 func_001F93C0(const C_008621F8* v);
extern "C" C_008621F8 func_008CF250(const C_008621F8& v, f32 s);
extern "C" C_008621F8 func_008D0AE0(C_008621F8* a, C_008621F8* b);
extern "C" f32 func_001F93A0(const C_008621F8* v);
struct E8DCA40 {
    u8 state;
    u8 pad1[7];
    f32 radius;
    u8 padC[4];
    C_008621F8 unk10;
    C_008621F8 unk20;
    C_008621F8 unk30;
    u8 pad40[4];
    f32 unk44;
    bool IsOutside() { return func_001F93A0(&func_008D0AE0(&unk20, &unk10)) >= radius; }
};
extern "C" void func_008DCA40(E8DCA40* self, f32 dt) {
    func_001F92E0(&self->unk20, &self->unk30);
    func_001F92E0(&self->unk30, &func_008CF250(func_008CF250(func_008CF250(func_001F93C0(&self->unk30), self->radius), 0.005f), dt));
    f32 t = self->unk44 + dt;
    self->unk44 = t;
    if (t >= 1.0f) {
        self->unk44 = 1.0f;
    }
    if (self->IsOutside()) {
        self->state = 2;
    }
}
