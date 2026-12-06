#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
struct Sub { char pad[0x30]; C_0084A2C0 v; };
extern "C" void func_00290160(void* s, Sub* p, void* q);
extern "C" f32 func_001EC4E0(f32 t);
struct S {
    u8 b0; s32 n4;
    char pad[0x20 - 8];
    C_0084A2C0 v20;
    C_0084A2C0 v30;
    Sub a;
    Sub b;
};
extern "C" void CNNExtractMotion_vfunc02(S* s, void* pa, void* pb, f32 t, f32 u) {
    if (s->b0 && s->n4 > 0) {
        Sub* a = &s->a;
        Sub* b = &s->b;
        func_00290160(s, a, pa);
        func_00290160(s, b, pb);
        func_000DB420(&s->v20, func_000ED300(func_0016F6D0(b->v, 1.0f - u), func_0016F6D0(a->v, u)));
        func_000DB420(&s->v30, func_0016F6D0(s->v20, 1.0f / func_001EC4E0(t)));
    }
}
/* CNNExtractMotion_vfunc02 was func_00290020 (address 0x00290020); evidence: analysis/naming/names.csv */
