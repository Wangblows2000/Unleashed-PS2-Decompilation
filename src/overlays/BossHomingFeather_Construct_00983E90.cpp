#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX() { func_001F94C0(this); }
    virtual ~CVector_PHOENIX() {}
};
struct R { f32 x, y, z; void* vt; };
struct V4 { f32 x, y, z, w; };
struct Q { u8 b[0x40]; };
extern "C" u8 D_0086BA78[];
extern "C" R func_00984190(void* a, const void* b);
extern "C" void CVector_Destruct_PHOENIX(void*, s32);
extern "C" void func_00984160(V4*, const V4*);
static inline void kill(const R& r) { ((R*)&r)->vt = D_0086BA78; }
static inline void kill2(const R& r) { CVector_Destruct_PHOENIX((void*)&r, -1); }
struct P {
    V4 q; CVector_PHOENIX v10, v20, v30, v40; s32 f50; f32 f54; s32 f58; f32 f5C; s32 f60, f64;
};
struct CC_0099BF30 {
    V4 q; CVector_PHOENIX v10, v20, v30, v40; s32 f50; f32 f54; s32 f58; f32 f5C; s32 f60, f64;
    u8 p68[0xC];
    CC_0099BF30();
    void Set(const P* o) {
        func_00984160(&q, &o->q);
        kill2(func_00984190(&v10, &o->v10));
        kill2(func_00984190(&v20, &o->v20));
        kill2(func_00984190(&v30, &o->v30));
        kill2(func_00984190(&v40, &o->v40));
        f50 = o->f50; f54 = o->f54; f58 = o->f58; f5C = o->f5C; f60 = o->f60; f64 = o->f64;
    }
};
struct CC_DisplayerBase_2 { u8 b[0x2C]; CC_DisplayerBase_2(); };
class M370 {
public:
    virtual void a0(); virtual void a1(); virtual void a2(s32);
    char pad[0x13C];
};
class B1 {
public:
    char b1pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
};
class B2 {
public:
    char b2pad[0x28];
    virtual void w0();
};
class CC_EnemyShotBase : public B1, public B2 {
public:
    char p0[0x370 - 0x4C]; M370 m370; u8 m4B0[0x20]; Q m4D0; u8 p510[0x10]; CVector_PHOENIX u520; u8 p530[0x70];
    CVector_PHOENIX u5A0; u8 p5B0[0x30]; s32 u5E0, u5E4; u8 p5E8[0xE70 - 0x5E8];
    CC_EnemyShotBase(void*);
};
class BossHomingFeather : public CC_EnemyShotBase {
public:
    CC_DisplayerBase_2 mE70; s32 uE9C; CVector_PHOENIX uEA0, uEB0; CC_0099BF30 mEC0; u8 uF34;
    BossHomingFeather(P* a);
};
extern void* D_00872D88;
extern s8 D_008742D0;
extern u8 D_0099FE30[];
extern u8 D_0099FE20[];
extern "C" Q D_007C2DE0;
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct(void*, s32);
extern "C" void func_00109F00(void*, s32, B2*);
extern "C" void* func_001F7C90(s32, s32);
struct N { u8 p[0x14]; s32 u14; };
extern "C" N* func_000FDA10(void*, s32);
extern "C" void func_000DA520(void*, void*, N*);
extern "C" void func_001FA490(Q*, const Q*);
extern "C" void func_001F9E80(Q*, P*);
extern "C" void func_001FA0B0(Q*, CVector_PHOENIX*);
static inline void* GetX() {
    if (!D_00872D88) {
        if (!D_008742D0) {
            CMessageManager_Construct(D_0099FE30);
            __register_global_object(D_0099FE30, (void*)CMessageManager_Destruct, D_0099FE20);
            D_008742D0 = 1;
        }
        D_00872D88 = D_0099FE30;
    }
    return D_00872D88;
}
BossHomingFeather::BossHomingFeather(P* a) : CC_EnemyShotBase(a), uE9C(0), uF34(0) {
    func_00109F00(GetX(), 1, this);
    void* g = func_001F7C90(1, 0x17);
    m370.a2(func_000FDA10(func_000FDA10(g, 0), 3)->u14);
    func_000DA520(m4B0, &m370, func_000FDA10(g, 1));
    u5E4 = 0;
    u5E0 = (s32)a->f5C;
    kill(func_00984190(&u520, &a->v10));
    kill(func_00984190(&u5A0, &a->v20));
    func_001FA490(&m4D0, &D_007C2DE0);
    func_001F9E80(&m4D0, a);
    func_001FA0B0(&m4D0, &u520);
    mEC0.Set(a);
}
