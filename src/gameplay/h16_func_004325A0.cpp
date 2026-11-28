#include "common.h"
struct H325 { s32 a; s32 b; s32 c; };
struct Src325 { u8 p0[4]; s32 n; s32 m; };
struct E325 {};
extern "C" void func_00432690(H325* self, s32 a1, s32 a2, E325 e);
extern "C" H325* func_004325A0(H325* self, Src325* s) {
    E325 e;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    func_00432690(self, s->m, s->m + (s->n << 4), e);
    return self;
}
