#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
struct Q { f32 x, y, z, w; };
struct CC_00999A10 { Q q; CVector_MORAY a; f32 f20; f32 f24; CC_00999A10(); };
extern "C" void* func_000D6BD0(unsigned int);
struct CC_00999D50 {
    u8 pad[0x230];
    CC_00999D50(CC_00999A10*);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" u8 D_007C2DE0[];
extern "C" s32 func_00680488();
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001F9EC0(M*, s32);
extern "C" void func_001F9FE0(M*, s32);
extern "C" void func_001F9F50(M*, s32);
extern "C" Q func_001F8B90(const M*);
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
struct S { u8 p0[0x20]; CC_00999D50* arr[24]; u32 u80; };
extern "C" void func_009A1590(S* s, const CVector_MORAY* v, f32 x);
extern "C" void func_009A1740(S* s);
extern "C" void func_009A1390(S* s, const CVector_MORAY* v, f32 x, f32 y) {
    func_009A1590(s, v, x);
    if (s->u80 >= 24) func_009A1740(s);
    for (u32 i = 0; i < 24; i++) {
        if (!s->arr[i]) {
            CC_00999A10 p;
            M m;
            func_001FA490(&m, D_007C2DE0);
            func_001F9EC0(&m, (s32)(182.04443359375f * ((f32)(func_00680488() % 20) - 10.0f)));
            func_001F9FE0(&m, (s32)(182.04443359375f * ((f32)(func_00680488() % 20) - 10.0f)));
            func_001F9F50(&m, (s32)(182.04443359375f * (f32)(func_00680488() % 360)));
            p.q = func_001F8B90(&m);
            func_00984220(&p.a, v);
            p.f20 = x;
            p.f24 = y;
            s->arr[i] = new CC_00999D50(&p);
            s->u80++;
            break;
        }
    }
}
