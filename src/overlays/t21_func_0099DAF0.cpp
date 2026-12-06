#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874350;
extern u8 D_009A6450[];
extern u8 D_009A68D0[];
extern s32 D_009A37D8[];
extern void* D_00872F48;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
s32 func_002AF780(void* m, s32 id, void* mat, s32 a, s32 b);
void func_002C5C30(s32 a, s32 b, s32 c, s32 d);
void func_001ECC90(void* p, s32 a);
}
static inline void* Mgr2() {
    if (!D_00873234) {
        if (!D_00874350) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A68D0);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
struct M { u8 b[0x40]; };
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
    virtual void unk_v1();
};
extern "C" CVector_MORAY func_001F9D00(const M&);
struct P { u8 p0[0xA8]; void* uA8; u8 pAC[0xB4 - 0xAC]; void* uB4; u8 pB8[0xC0 - 0xB8]; void* uC0; };
extern "C" P* func_002EFB60();
extern "C" void func_003D36F0(void* p, const CVector_MORAY& v);
extern "C" void func_003D3BC0(void* p, const CVector_MORAY& v);
extern "C" void func_003D3890(void* p, const CVector_MORAY& v);
class S {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(s32, s32, s32, f32);
    u8 p20[0xCC - 0x20]; f32 uCC; u8 pD0[0xA04 - 0xD0]; s32 uA04; u8 pA08[0xA84 - 0xA08]; s32 uA84;
    u8 pA88[0x1074 - 0xA88]; s32 u1074; u8 p1078[0x10C4 - 0x1078]; s32 u10C4;
};
struct T { u8 p0[0x5C]; s32 u5C; };
extern "C" S* func_00164070(T* t);
extern "C" f32 func_001640A0(T* t);
extern "C" void func_00987980(S* s, s32 a, M* m);
extern "C" s32 func_0098D780(S* s, s32 a, s32 b, s32 c);
extern "C" void func_009862B0(S* s, s32 a);
extern "C" void BossMoray_CStateDie_vfunc04_MORAY(T* t) {
    t->u5C = 0;
    S* s = func_00164070(t);
    s->uA04 = 8;
    s->uA84 = 0;
    s->v26(0x1C, 0, 0, 0.2f);
    func_002C5C30(0x201FA9, 0, 0, 0);
    M m;
    func_00987980(s, D_009A37D8[0], &m);
    s->u1074 = func_002AF780(Mgr2(), 0x8C, &m, 0, 0);
    func_0098D780(s, 0x21FAE, 0, -1);
    s->u10C4 = func_0098D780(s, 0x251FAE, 0, -1);
    s->uCC = 0.5f * (func_001640A0(t) / 2.0f);
    func_009862B0(s, 1);
    func_001ECC90(D_00872F48, 0);
    func_003D36F0(func_002EFB60()->uC0, func_001F9D00(m));
    func_003D3BC0(func_002EFB60()->uA8, func_001F9D00(m));
    func_003D3890(func_002EFB60()->uB4, func_001F9D00(m));
}
