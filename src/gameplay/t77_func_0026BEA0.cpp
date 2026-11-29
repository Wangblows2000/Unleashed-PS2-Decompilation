#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct S { char pad[0x37C]; u8 b37C; char pad2[0x418 - 0x37D]; s32 f418; };
extern "C" const C_0084A2C0* func_001EF220(S*);
extern "C" C_0084A2C0 func_000ED2F0(C_0084A2C0*, const C_0084A2C0&);
extern "C" f32 func_001F93B0(C_0084A2C0*);
extern "C" void func_002485E0(S*, s32, s32);
extern "C" void func_0026BEA0(void* self, S* s, C_0084A2C0* t, f32 h) {
    if (s->f418 == 0) {
        C_0084A2C0 v = *func_001EF220(s);
        if (v.y < h) return;
        {
            C_0084A2C0 d = func_000ED2F0(t, v);
            d.y *= 0.25f;
            f32 len = func_001F93B0(&d);
            f32 lim = 4.0f;
            if (!s->b37C) lim = 1.0f;
            if (len < lim) func_002485E0(s, 1, 0);
        }
    }
}
