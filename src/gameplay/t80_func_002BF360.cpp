#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct M2BF360 { f32 m[16]; M2BF360(const M2BF360& o); };
extern "C" M2BF360 func_001F8A30(void* a);
extern "C" C_0084A2C0 func_002BEEC0(void* s, const M2BF360& m, s32 ang);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
struct S2BF360 {
    char pad0[0x130];
    f32 f130; f32 f134; f32 f138;
    char pad13C[0x140 - 0x13C];
    char m140[0x10];
    f32 f150; f32 f154; f32 f158;
    char pad15C[0x160 - 0x15C];
    f32 f160; f32 f164; f32 f168;
    char pad16C[0x170 - 0x16C];
    f32 f170; f32 f174;
    s32 a178; s32 a17C;
};
extern "C" f32* func_002BF360(S2BF360* s) {
    s32 d = s->a178 - s->a17C;
    if (d != 0) {
        if (!(d & 0x8000)) s->a178 = s->a17C + 0x4000;
        else s->a178 = s->a17C - 0x4000;
        s->a17C = s->a178;
        func_000DB420(&s->f160, func_002BEEC0(s, func_001F8A30(s->m140), s->a178));
    }
    f32 hi = 0.39999998f + s->f174;
    if (s->f154 < hi) {
        s->f154 = hi;
    } else {
        f32 lo = -1.1999999f + s->f170;
        if (s->f154 > lo) s->f154 = lo;
    }
    s->f150 = s->f130 + 0.39999998f * s->f160;
    s->f158 = s->f138 + 0.39999998f * s->f168;
    return &s->f150;
}
