#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct G { u8 pad[0x28]; f32 f28; };
extern G* D_00872F48;
struct S { u8 p0[8]; f32 f8; u8 pC[4]; f32 f10; f32 f14; f32 f18; u32 fl; V v20; V v30; V v40; };
extern "C" {
V func_000ED2F0(const V* a, const V* b);
void func_0035C040(S* s, f32 t);
V func_0016F6D0(const V* a, f32 f);
V func_000ED300(const V* a, const V* b);
V func_000DB420(const V* a, const V* b);
}
static inline f32 wrap(f32 v, f32 m) { if (m) return v - m * (f32)(u32)(v / m); return 0.0f; }
extern "C" void MoveLineSystem_vfunc01(S* s, f32 dt) {
    V a = func_000ED2F0(&s->v30, &s->v20);
    s32 b1 = (s->fl & 1) != 0;
    if (b1) s->f14 = D_00872F48->f28; else s->f14 += dt;
    s->f14 = wrap(s->f14, s->f10);
    s32 b2 = (s->fl & 2) != 0;
    if (b2) {
        s->f14 = wrap(s->f14, s->f8);
    }
    func_0035C040(s, s->f14);
    V b = func_0016F6D0(&a, s->f18);
    V c = func_000ED300(&s->v20, &b);
    func_000DB420(&s->v40, &c);
}
/* MoveLineSystem_vfunc01 was func_0035C410 (address 0x0035C410); evidence: analysis/naming/names.csv */
