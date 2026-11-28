#include "common.h"
struct O32 {
    s32 f0, f4; u8 f8; u8 pad9[3];
    s32 fC, f10, f14, f18, f1C;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44;
    s32 f48; u8 f4C;
};
extern "C" void func_0034BD30(void*);
extern "C" O32* func_0034C710(O32* self) {
    s32* m = &self->fC;
    m[0] = 0;
    m[1] = 0;
    m[2] = 0;
    self->f0 = 0;
    self->f4 = 0;
    self->f8 = 1;
    self->f4C = 0;
    self->f48 = 0;
    self->f18 = 0;
    self->f1C = 0;
    self->f20 = 100.0f;
    self->f24 = 100.0f;
    self->f30 = 0.0f;
    self->f34 = 0.0f;
    self->f2C = 20.0f;
    self->f38 = 0.0f;
    self->f3C = -1.0f;
    self->f28 = 0.0f;
    self->f40 = 1.0f;
    self->f44 = 0.0f;
    func_0034BD30(m);
    return self;
}
