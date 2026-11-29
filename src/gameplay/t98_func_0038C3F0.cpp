#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_001FA0A0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct Q { f32 q[4]; };
struct M {
    f32 m[16];
    M& operator=(const M& o) { func_001FA490(this, &o); return *this; }
};
struct P { char pad[0x120]; M m120; };
struct E { s32 type; char pad4[0xC]; f32 f10, f14, f18; char pad1C[4]; s32 i20; };
struct S { char pad[0x150]; M m150; M m190; char pad1D0[7]; u8 b1D7; };
extern "C" P* D_00872F48;
extern "C" void* D_00872D94;
extern "C" void* D_00872CE8;
extern "C" void func_000ED0C0(void*, V*, Q*);
extern "C" M func_001FA1B0(const Q&);
extern "C" void func_001F9D70(M*, const V&);
extern "C" M func_001FA2C0(s32);
extern "C" s32 func_0038C3F0(S* s, E* e) {
    M mm;
    switch (e->type) {
    default:
        return 0;
    case 0: {
        M* src = &D_00872F48->m120;
        s->m150 = *src;
        s->m190 = *src;
        s->b1D7 = 0;
        break;
    }
    case 1: {
        if (!D_00872D94) return 0;
        void* x = D_00872CE8;
        if (!x) return 0;
        V v;
        Q q;
        func_000ED0C0(x, &v, &q);
        mm = func_001FA1B0(q);
        func_001F9D70(&mm, v);
        s->m150 = mm;
        s->m190 = mm;
        s->b1D7 = 1;
        break;
    }
    case 4:
        func_001FA0A0(&mm);
        func_001FA2C0(e->i20);
        func_001F9D70(&mm, V(e->f10, e->f14, e->f18));
        s->m150 = mm;
        s->m190 = mm;
        s->b1D7 = 4;
        break;
    }
    return 1;
}
