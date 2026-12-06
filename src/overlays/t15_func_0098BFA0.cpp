#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
class UnkVirt_0098BFA0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(s32, f32, s32, s32); virtual void v27(); virtual s32 v28();
};
class S : public UnkVirt_0098BFA0 {
public:
    u8 p20[0x4D0 - 0x20]; M m4D0; u8 p510[0x594 - 0x510]; void* p594;
    u8 p598[0xBEC - 0x598]; s32 wBEC; u8 pBF0[0xDD8 - 0xBF0]; void* pDD8; u8 pDDC[8]; s32 wDE4;
};
extern "C" char D_007C2DE0[];
extern "C" s32 D_009A3790[];
extern "C" char D_009A3A68[];
extern "C" void func_001FA490(void*, const void*);
extern "C" s32 func_00681890(s32, const char*);
extern "C" s32 func_0039CCF0(void*, s32, M*, M*);
extern "C" void func_001F9EC0(M*, s32);
extern "C" CVector_MORAY func_001F9C80(const M*);
extern "C" CVector_MORAY func_001F9CF0(const M*);
extern "C" CVector_MORAY func_001F9CA0(const M*);
extern "C" CVector_MORAY func_001F9D00(const M*);
extern "C" void func_001F9D50(M*, const CVector_MORAY*);
extern "C" void func_001F9D10(M*, const CVector_MORAY*);
extern "C" void func_001F9D30(M*, const CVector_MORAY*);
extern "C" void func_001F9D70(M*, const CVector_MORAY*);
extern "C" void func_003BFB60(void*, M*);
extern "C" void func_003BFAE0(void*);
extern "C" s32 func_0098D780(S*, s32, s32, s32);
extern "C" void func_0098BFA0(S* s) {
    if (s->v28() == 0) return;
    s->v26(0x1D, 1.0f, 0, 0);
    M m;
    func_001FA490(&m, D_007C2DE0);
    s32 k;
    if (s->p594 == 0 || func_00681890(k = D_009A3790[0], D_009A3A68) == 0 || func_0039CCF0(s->p594, k, &m, &s->m4D0) == 0) {
        func_001FA490(&m, &s->m4D0);
    }
    func_001F9EC0(&m, 0x11C7);
    M m2;
    func_001FA490(&m2, D_007C2DE0);
    func_001F9D50(&m2, &func_001F9C80(&m));
    func_001F9D10(&m2, &func_001F9CF0(&m));
    func_001F9D30(&m2, &func_001F9CA0(&m));
    func_001F9D70(&m2, &func_001F9D00(&m));
    func_003BFB60(s->pDD8, &m2);
    func_003BFAE0(s->pDD8);
    func_0098D780(s, 0x201FAE, 0, -1);
    s->wDE4 = 0;
    s->wBEC = 2;
}
