#include "common.h"
struct P470D90 {
    char pad0[0x564]; f32 f564; char pad568[2]; u8 b56A; char pad56B; u8 b56C;
    char pad56D[0x5B8 - 0x56D]; u8 b5B8; char pad5B9[0x69C - 0x5B9]; f32 f69C;
};
struct S470D90 { char pad0[0x5C]; f32 f5C; f32 f60; };
extern "C" P470D90* func_00164070(S470D90* s);
extern "C" void func_00474BC0(P470D90* p, f32 f);
extern "C" void func_004708C0(P470D90* p, u8 n);
extern "C" void func_00470D90(S470D90* self) {
    P470D90* p = func_00164070(self);
    if (self->f5C) self->f5C = self->f5C - p->f564;
    if (self->f60) self->f60 = self->f60 - p->f564;
    if (p->b56A != 3 && self->f5C <= 0.0f) {
        if (p->b5B8) func_00474BC0(p, p->f69C);
        func_004708C0(p, p->b56A + 4);
    } else if (p->b56C != 3 && self->f60 <= 0.0f) {
        func_004708C0(p, p->b56C + 1);
    }
}
