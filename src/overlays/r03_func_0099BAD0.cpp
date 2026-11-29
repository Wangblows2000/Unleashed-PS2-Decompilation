#include "common.h"
struct F3 { f32 x, y, z; };
extern "C" const F3 D_009A4DF0[];
class UnkVirt_0099BAD0 { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); };
class S : public UnkVirt_0099BAD0 {
public:
    u8 p20[0x220 - 0x20]; s32 w220; s32 w224; s32 w228; F3 c; u8 p238[8]; f32 t;
};
extern "C" void func_0099BAD0(S* s) {
    s->t += s->v1();
    if (s->t >= 1.0f) {
        s->t = 0.0f;
        s->c.x = D_009A4DF0[s->w224].x;
        s->c.y = D_009A4DF0[s->w224].y;
        s->c.z = D_009A4DF0[s->w224].z;
        s->w220 = 2;
    } else {
        f32 dx = D_009A4DF0[s->w224].x - D_009A4DF0[s->w228].x;
        f32 dy = D_009A4DF0[s->w224].y - D_009A4DF0[s->w228].y;
        f32 dz = D_009A4DF0[s->w224].z - D_009A4DF0[s->w228].z;
        s->c.x = D_009A4DF0[s->w228].x + dx * s->t;
        s->c.y = D_009A4DF0[s->w228].y + dy * s->t;
        s->c.z = D_009A4DF0[s->w228].z + dz * s->t;
    }
}
