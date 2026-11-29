#include "common.h"
struct M { f32 f[15]; };
extern "C" void func_000D7A30(M* m);
struct O { u8 p0[0x2C]; f32 a2c, a30, a34; u8 p1[4]; f32 a3c, a40, a44; u8 p2[4]; f32 a4c, a50, a54; u8 p3[4]; f32 a5c, a60, a64;
    u8 p4[0x48]; f32 ab0, ab4, ab8; u8 p5[4]; f32 ac0, ac4, ac8; };
extern "C" void func_00243490(O* o) {
    M m;
    func_000D7A30(&m);
    o->a2c = m.f[0]; o->a30 = m.f[1]; o->a34 = m.f[2];
    o->a3c = m.f[4]; o->a40 = m.f[5]; o->a44 = m.f[6];
    o->a4c = m.f[8]; o->a50 = m.f[9]; o->a54 = m.f[10];
    o->ab0 = o->a4c; o->ab4 = o->a50; o->ab8 = o->a54;
    o->ac0 = o->a3c; o->ac4 = o->a40; o->ac8 = o->a44;
    o->a5c = m.f[12]; o->a60 = m.f[13]; o->a64 = m.f[14];
}
