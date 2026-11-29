#include "common.h"
extern "C" void func_001F94C0(void* v);
extern "C" void func_001F9760(void* v, const void* src);
struct C_00866548 {
    f32 x; f32 y; f32 z;
    C_00866548() { func_001F94C0(this); }
    C_00866548(const C_00866548& s) { func_001F9760(this, &s); }
    virtual ~C_00866548() {}
};
struct S {
    char pad0[0x520];
    C_00866548 v520;
    char pad1[0xCC0 - 0x530];
    char vCC0[0xD28 - 0xCC0];
    u32 cnt;
    char pad2[0xD38 - 0xD2C];
    f32 timer;
    f32 acc;
};
extern "C" f32 D_00870654;
extern "C" f32 D_008705D8;
extern "C" f32 D_00870468;
extern "C" s32 func_00680488();
extern "C" C_00866548 func_00922820(S* self);
extern "C" C_00866548 func_008D0250(void* p, const C_00866548& c);
extern "C" s32 func_00922070(S* self, C_00866548 v);
extern "C" s32 func_009221A0(S* self);
extern "C" void func_00921EF0(S* self, f32 dt) {
    self->timer -= dt / 60.0f;
    if (self->timer <= 0.0f) {
        func_008D0250(self->vCC0, func_00922820(self));
        self->timer = D_00870654 + D_008705D8 * (4.656613e-10f * (f32)func_00680488());
        func_00922070(self, self->v520);
        bool c = self->v520.y < func_00922820(self).y;
        if (c) {
            if (func_009221A0(self)) {
                self->acc += 1.0f;
                if (++self->cnt > 15) {
                    self->acc = D_00870468;
                }
            } else {
                self->acc = D_00870468;
                self->cnt = 0;
            }
        } else {
            self->acc = D_00870468;
            self->cnt = 0;
        }
    }
}
