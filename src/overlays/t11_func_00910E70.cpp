#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() { func_001F94C0(this); }
    virtual ~C_008621F8() {}
};
struct O_00910E70 {
    u8 pad0[0xA8C];
    void* pA8C;
    u8 padA90[0xAF0 - 0xA90];
    C_008621F8 vAF0;
    u8 padB00[0xB40 - 0xB00];
    C_008621F8 vB40;
    C_008621F8 vB50;
    u8 padB60[0xD20 - 0xB60];
    O_00910E70* pD20;
    u8 padD24[0xD38 - 0xD24];
    s32 iD38;
};
extern "C" C_008621F8 func_00912E50(O_00910E70* self);
extern "C" f32 func_00238880(void* p, const C_008621F8& v, f32 a, f32 b);
extern "C" f32 func_00238420(void* p);
extern "C" void func_002384D0(void* p, f32 f);
extern "C" void func_00238480(void* p, C_008621F8* v);
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
extern "C" void func_00910E70(O_00910E70* self) {
    C_008621F8 v = func_00912E50(self);
    f32 r = func_00238880(self->pA8C, v, 100.0f, 1.0f);
    if (r >= func_00238420(self->pA8C)) {
        func_002384D0(self->pA8C, r);
        C_008621F8 w;
        func_00238480(self->pA8C, &w);
        func_008CF260(&self->vAF0, v);
        O_00910E70* o = self->pD20;
        if (o && self->iD38 == o->iD38) {
            func_008CF260(&o->vAF0, v);
        }
    }
    func_008CF260(&self->vB50, self->vB40);
    func_001F94C0(&self->vB40);
}
