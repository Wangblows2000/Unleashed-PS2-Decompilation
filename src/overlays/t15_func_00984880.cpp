#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_MORAY() {}
};
struct M { char b[64]; };
struct CC_003BF830 { void* w0; u8 p4[0xC]; M m; s32 w50; f32 w54; s32 w58; u8 p5C[4]; CC_003BF830(); };
extern "C" void* func_000D6BD0(unsigned int);
struct CC_EnemyGenerator {
    u8 pad[0x2A0];
    CC_EnemyGenerator(CC_003BF830*);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct S { u8 p0[0xDC4]; CC_EnemyGenerator* a[5]; };
extern "C" char D_007C2DE0[];
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_001F9F50(M*, s32);
extern "C" void func_001FA0B0(M*, const CVector_MORAY*);
extern "C" void* func_0098D5E0(S*, u32);
extern "C" void func_003BFAC0(CC_EnemyGenerator*);
extern "C" void func_00984880(S* s) {
    for (u32 i = 0; i < 5; i++) {
        M m;
        func_001FA490(&m, D_007C2DE0);
        func_001F9F50(&m, (s32)(182.04444f * (72.0f * i)));
        func_001FA0B0(&m, &CVector_MORAY(20.0f, 4.7f, 0.0f));
        CC_003BF830 p;
        p.w0 = func_0098D5E0(s, i);
        func_001FA490(&p.m, &m);
        p.w50 = 1;
        p.w54 = 5.0f;
        p.w58 = 0;
        s->a[i] = new CC_EnemyGenerator(&p);
        func_003BFAC0(s->a[i]);
    }
}
