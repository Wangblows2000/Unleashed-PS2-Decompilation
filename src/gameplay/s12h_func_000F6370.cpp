#include "common.h"
struct V3 { f32 x, y, z; };
class C_0084A2C0;
extern "C" void func_00517E30(C_0084A2C0* t, const V3* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(const V3* p) { func_00517E30(this, p); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" f32 func_001F93A0(const V& v);
extern "C" void func_000D7590(const V& v, s32* a, s32* b);
extern "C" f32 func_000F28E0(f32 a);
inline f32 ab(f32 x) { return x < 0.0f ? -x : x; }
struct S {
    char pad0[0x190]; V3 a, b, c; char pad1b4[0x1C4 - 0x1B4]; s32 f1C4; s32 f1C8; char pad1cc[0x1D0 - 0x1CC];
    f32 f1D0; f32 f1D4; s32 f1D8; char pad1dc[0x1F0 - 0x1DC]; s32 f1F0;
};
extern "C" void func_000F6370(S* s, f32 dt, const V3* pa, const V3* pb, const V3* pc) {
    s32 i, j;
    V3 va = *pa;
    V3 vb = *pb;
    V3 vc = *pc;
    s->a.x = s->a.x + va.x * dt;
    s->a.y = s->a.y + va.y * dt;
    s->a.z = s->a.z + va.z * dt;
    s->b.x = s->b.x + vb.x * dt;
    s->b.y = s->b.y + vb.y * dt;
    s->b.z = s->b.z + vb.z * dt;
    s->c.x = s->c.x + vc.x * dt;
    s->c.y = s->c.y + vc.y * dt;
    s->c.z = s->c.z + vc.z * dt;
    if (s->f1F0 == 1) {
        s->f1D0 = s->f1D0 + dt * func_001F93A0(func_000ED2F0(V(&va), V(&vc)));
        func_000D7590(func_000ED2F0(V(&vc), V(&va)), &i, &j);
        f32 p0 = func_000F28E0(0.0054931640625f * (f32)i);
        f32 q0 = func_000F28E0(0.0054931640625f * (f32)j);
        if (s->f1D8 == 0) {
            s->f1C4 = (s32)(182.04444885253906f * (p0 * dt));
            s->f1C8 = (s32)(182.04444885253906f * (q0 * dt));
        } else {
            f32 p1 = func_000F28E0(0.0054931640625f * (f32)s->f1C4 / s->f1D4);
            f32 q1 = func_000F28E0(0.0054931640625f * (f32)s->f1C8 / s->f1D4);
            if (180.0f < ab(p1 - p0)) {
                if (p1 < 0.0f) p0 = p0 - 360.0f; else p0 = p0 + 360.0f;
            }
            if (180.0f < ab(q1 - q0)) {
                if (q1 < 0.0f) q0 = q0 - 360.0f; else q0 = q0 + 360.0f;
            }
            p1 = func_000F28E0(p1 * s->f1D4 + p0 * dt);
            q1 = func_000F28E0(q1 * s->f1D4 + q0 * dt);
            s->f1C4 = (s32)(182.04444885253906f * p1);
            s->f1C8 = (s32)(182.04444885253906f * q1);
        }
    }
    s->f1D4 = s->f1D4 + dt;
    s->f1D8++;
}
