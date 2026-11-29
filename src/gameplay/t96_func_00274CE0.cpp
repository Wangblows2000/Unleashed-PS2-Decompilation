#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct M { f32 m[16]; };
extern "C" const f32 D_007CA8F0[];
extern "C" f32 D_008702B4;
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" char D_0087C600[];
extern "C" char D_00881230[];
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
extern "C" void func_00539F80(void*, void (*)(void*, s32), void*);
extern "C" void* func_00274C50(s32, s32);
extern "C" void func_001FA2C0(M*, s32);
extern "C" C_0084A2C0 func_000ED300(const void*, const C_0084A2C0&);
extern "C" void func_001F9D70(M*, const C_0084A2C0*);
extern "C" s32 func_002AF780(void*, void*, M*, void*, s32);
struct S { s32 f0; char pad4[0xC]; char f10[0x14]; s32 f24; char pad28[4]; f32 f2C; char pad30[0x10]; s32 f40; };
struct T { char pad[0x3E0]; f32 f3E0; char pad2[0x2774 - 0x3E4]; s32 f2774; };
static inline void* inst() {
    if (D_00873234 == 0) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00881230);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_00274CE0(S* s, T* t, s32 idx) {
    s32 fire = 0;
    if (s->f0 >= 0) {
        s->f2C = s->f2C + t->f3E0;
        if (s->f2C <= D_007CA8F0[idx] && s->f40 == t->f2774) {
        } else {
            fire = 1;
        }
    } else {
        fire = 1;
    }
    if (fire == 1) {
        void* r = func_00274C50(s->f40 = t->f2774, idx);
        if (r) {
            M m;
            func_001FA2C0(&m, s->f24);
            func_001F9D70(&m, &func_000ED300(s->f10, C_0084A2C0(0.0f, D_008702B4, 0.0f)));
            s->f0 = func_002AF780(inst(), r, &m, t, 1);
            s->f2C = 0.0f;
        }
    }
}
