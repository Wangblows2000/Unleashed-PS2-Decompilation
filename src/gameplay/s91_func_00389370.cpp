#include "common.h"
struct V4_91 { f32 a, b, c, d; };
struct Blk91 { V4_91 v; int w[27]; int tail; };
struct S91 { char pad[4]; Blk91 b[3]; int z184; int z188; int z18c; int z190; };
extern "C" void func_00389370(S91* self, Blk91* src, int a2) {
    self->b[2] = *src;
    self->b[0] = *src;
    self->b[1] = *src;
    self->z184 = 0;
    self->z188 = 0;
    self->z18c = a2;
    self->z190 = 0;
}
