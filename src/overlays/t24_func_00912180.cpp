#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
    virtual ~C_008621F8() {}
};
struct O912180 {
    u8 pad0[0x594];
    void* unk594;
    u8 pad598[0xB18 - 0x598];
    f32 unkB18;
    u8 padB1C[0xB28 - 0xB1C];
    f32 unkB28;
    u8 padB2C[0xB40 - 0xB2C];
    C_008621F8 unkB40;
    u8 padB50[0xB88 - 0xB50];
    s32 unkB88;
    u8 padB8C[0xB9C - 0xB8C];
    s32 unkB9C;
    s32 unkBA0;
};
extern "C" C_008621F8 func_00910FA0(O912180* self, C_008621F8 v);
extern "C" s32 func_0039CC40(void* p);
extern "C" void func_009128A0(O912180* self, u8 next, s32 a, s32 flag, f32 blend, s32 b);
extern "C" void func_00912180(O912180* self) {
    if (!self->unkB9C) {
        self->unkBA0 = 0;
        return;
    }
    C_008621F8 v = func_00910FA0(self, self->unkB40);
    s32 next = 1;
    s32 cur = func_0039CC40(self->unk594);
    s32 flag = 1;
    f32 blend = self->unkB88 ? 0.1f : 0.2f;
    if (cur == 11) {
        if (v.x > 0.1f) return;
    } else if (cur == 12) {
        if (v.x < -0.1f) return;
    }
    if (self->unkB18 - self->unkB28 <= -0.5f) {
        next = 8;
        flag = 0;
    } else if (v.x > 0.2f) {
        if (self->unkBA0 < 0) self->unkBA0 = 0;
        if (++self->unkBA0 >= 4) {
            self->unkBA0 = 0;
            next = 11;
        }
    } else if (v.x < -0.2f) {
        if (self->unkBA0 > 0) self->unkBA0 = 0;
        if (--self->unkBA0 < -3) {
            self->unkBA0 = 0;
            next = 12;
        }
    } else {
        self->unkBA0 = 0;
    }
    if (cur != next) func_009128A0(self, next, 0, flag, blend, 0);
}
