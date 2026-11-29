#include "common.h"
struct S {
    char pad0[0x594]; s32 f594;
    char pad1[0xA60 - 0x598]; s32 fA60;
    char pad2[0xB1C - 0xA64]; f32 fB1C;
};
extern "C" void func_0039C140(s32 a, s32 b);
extern "C" void func_0095F780(S* self, s32 mode) {
    self->fA60 = 0;
    self->fB1C = 0.5f;
    func_0039C140(self->f594, 3);
    switch (mode) {
    case 0: self->fB1C = 1.0f; break;
    case 1: self->fB1C = 1.0f; break;
    case 5: self->fB1C = 1.0f; break;
    case 6: self->fB1C = 1.0f; break;
    case 7: self->fA60 = 1; self->fB1C = 1.0f; break;
    case 8: self->fA60 = 1; self->fB1C = 1.0f; break;
    case 9: self->fB1C = 1.0f; break;
    case 0x17: self->fA60 = 1; break;
    case 0x1A: self->fB1C = 2.0f; break;
    case 0x1B: self->fB1C = 2.0f; break;
    case 0x1C: self->fB1C = 1.0f; break;
    case 0x1D: self->fB1C = 1.0f; break;
    }
}
