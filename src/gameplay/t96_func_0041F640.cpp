#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" void func_001FA490(void*, const void*);
struct M {
    f32 m[16];
    M(const M& o) { func_001FA490(this, &o); }
};
extern "C" char* D_00872CE8;
extern "C" char* D_00872F48;
extern "C" M D_007C2DE0;
extern "C" f32 D_00870550;
extern "C" void func_001F9F50(M*, s32);
extern "C" void func_001F9EC0(M*, s32);
extern "C" V func_001FA590(const M&, const V&);
extern "C" V func_000ED300(const V&, const V&);
extern "C" void func_00298CE0(void*, s32, const V*, const V*, const V*, f32);
struct S { u8 b0; char pad[0xB]; f32 fC; f32 f10; f32 f14; s32 f18; };
extern "C" void func_0041F640(S* s) {
    void* o = *(void**)(D_00872CE8 + 0x6F8);
    if (s->b0 == 1) {
        M m(*(M*)(D_00872F48 + 0x120));
        V up(0.0f, 1.0f, 0.0f);
        M r(D_007C2DE0);
        func_001F9F50(&r, (s32)(D_00870550 * s->f14));
        func_001F9EC0(&r, (s32)(D_00870550 * s->f10));
        V a = func_000ED300(func_001FA590(r, V(0.0f, 0.0f, s->fC)), up);
        V b = func_001FA590(m, a);
        V c = func_001FA590(m, up);
        func_00298CE0(o, s->f18, &b, &V(0.0f, 1.0f, 0.0f), &c, -1.0f);
    }
}
