#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_MORAY() {}
};
struct CC_001F8AC0 { char b[16]; CC_001F8AC0(CVector_MORAY*, s32); };
struct M { char b[64]; };
struct S { u8 p0[0xB50]; s32 a[3]; u8 p1[0xBC8 - 0xB5C]; s32 c[5]; };
extern "C" char D_007C2DE0[];
extern "C" s32 D_009A6400[];
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_00987980(S*, s32, M*);
extern "C" void func_001F9E80(M*, CC_001F8AC0*);
extern "C" void func_002152F0(s32, M*);
extern "C" void func_00984640(S* s) {
    for (u32 i = 0; i < 5; i++) {
        CVector_MORAY v;
        if (i == 0) {
            func_00984220(&v, &CVector_MORAY(1.0f, 0.0f, 0.0f));
        } else {
            func_00984220(&v, &CVector_MORAY(0.0f, 0.0f, 1.0f));
        }
        CC_001F8AC0 q(&v, 0x3FFF);
        M m;
        func_001FA490(&m, D_007C2DE0);
        func_00987980(s, D_009A6400[i], &m);
        func_001F9E80(&m, &q);
        func_002152F0(s->c[i], &m);
    }
}
