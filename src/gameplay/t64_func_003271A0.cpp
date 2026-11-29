#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct E {
    u8 st; char pad[0xF]; char a[0x10]; char b[0x10]; char pad2[0x20];
    bool active() const { return st != 0; }
};
struct S { char pad[0x204]; f32 lim; char pad2[8]; E e[64]; };
extern "C" C_0084A2C0 func_000ED2F0(const void* a, const void* b);
extern "C" f32 func_001F93A0(const C_0084A2C0* v);
inline f32 dist(E* e) {
    if (e->st == 0) return 0.0f;
    C_0084A2C0 t = func_000ED2F0(e->b, e->a);
    return func_001F93A0(&t);
}
extern "C" void func_003271A0(S* s) {
    for (s32 i = 0; i < 64; i++) {
        s32 b = s->e[i].st != 0;
        if (b) {
            if (dist(&s->e[i]) > s->lim) {
                s->e[i].st = 2;
            }
        }
    }
}
