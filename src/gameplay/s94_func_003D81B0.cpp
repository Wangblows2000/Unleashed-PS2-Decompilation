#include "common.h"
extern "C" {
f32 func_003D8390(void* p);
f32 func_003D83B0(void* p);
void func_003D8520(void* p);
s32 func_003D8540(void* p);
void func_0051D590(s32 a, s32 b, s32 c, f32 v);
}
struct S94P { char pad[4]; s32 f4; char pad2[0x10]; s32 f18; };
struct S94O { char pad[4]; S94P* f4; char pad2[0x12]; u16 f1A; f32 f1C; };
extern "C" void func_003D81B0(S94O* self, f32 dt) {
    f32 a = func_003D8390(self);
    f32 b = func_003D83B0(self);
    if (self->f1A & 4) {
        f32 v = self->f1C - dt;
        self->f1C = v;
        if (v <= a) {
            if (self->f1A & 2) {
                self->f1C = b;
            } else {
                self->f1C = a;
                func_003D8520(self);
            }
        }
    } else {
        f32 v = self->f1C + dt;
        self->f1C = v;
        if (v >= b) {
            if (self->f1A & 2) {
                self->f1C = a;
            } else {
                self->f1C = b;
                func_003D8520(self);
            }
        }
    }
    s32 s2 = self->f4->f4;
    s32 s1 = self->f4->f18;
    func_0051D590(s1, s2, func_003D8540(self), self->f1C);
}
