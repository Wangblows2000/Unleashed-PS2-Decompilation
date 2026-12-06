#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern "C" void CMessageManager_Construct(void* obj);
extern "C" void CMessageManager_Destruct(void* obj, s32 flags);
extern "C" void func_00109F00(void* mgr, s32 a, void* p);
extern void* D_00873234;
extern s8 D_008742D4;
extern u8 D_0099FE70[];
extern u8 D_009A01E0[];
extern void* D_00872D88;
extern s8 D_008742D0;
extern u8 D_0099FE30[];
extern u8 D_009A01D0[];
static inline void* T16Mgr() {
    if (!D_00873234) {
        if (!D_008742D4) {
            func_002AF3C0(D_0099FE70);
            __register_global_object(D_0099FE70, (void*)func_002AF400, D_009A01E0);
            D_008742D4 = 1;
        }
        D_00873234 = D_0099FE70;
    }
    return D_00873234;
}
static inline void* T16Mgr2() {
    if (!D_00872D88) {
        if (!D_008742D0) {
            CMessageManager_Construct(D_0099FE30);
            __register_global_object(D_0099FE30, (void*)CMessageManager_Destruct, D_009A01D0);
            D_008742D0 = 1;
        }
        D_00872D88 = D_0099FE30;
    }
    return D_00872D88;
}
extern "C" void func_001F94C0(void* d);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX() { func_001F94C0(this); }
    virtual ~CVector_PHOENIX() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M() {} M(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
extern "C" void func_001FA0B0(void* m, const void* v);
extern "C" void func_001FA090(M* m, f32 x, f32 y, f32 z);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
struct CC_DisplayerBase_2 { char b[0x2C]; CC_DisplayerBase_2(); ~CC_DisplayerBase_2(); };
class UnkX_0099C260 {
public:
    char pad[0x1C];
    virtual ~UnkX_0099C260();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
class UnkB2_0099C260 { public: char pad[0x28]; virtual void w0(); };
class CC_Enemy_2 : public UnkX_0099C260, public UnkB2_0099C260 {
public:
    CC_Enemy_2(s32 a, f32 b, f32 c);
};
class BossShockWave : public CC_Enemy_2 {
public:
    char p0[0x4D0 - 0x4C];
    M u4d0;
    char p0b[0x10];
    u8 u520[0x10];
    char p1[0x590 - 0x530];
    CC_DisplayerBase_2 m590;
    void* p5bc;
    s32 u5c0;
    f32 u5c4;
    char p2[0x5D0 - 0x5C8];
    CVector_PHOENIX m5d0;
    s32 u5e0;
    f32 u5e4, u5e8, u5ec, u5f0, u5f4;
    void* p5f8;
    u8 u5fc;
    BossShockWave(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
    virtual ~BossShockWave();
};
BossShockWave::BossShockWave(const CVector_PHOENIX& a, const CVector_PHOENIX& b)
    : CC_Enemy_2(0, 0.0f, 0.0f), p5bc(0), u5e0(0), u5fc(0) {
    func_00109F00(T16Mgr2(), 1, (UnkB2_0099C260*)this);
    u5c0 = 0;
    u5c4 = 30.0f;
    func_00984190(*(CVector_PHOENIX*)u520, a);
    func_00984190(m5d0, b);
    func_001FA490(&u4d0, &D_007C2DE0);
    func_001FA0B0(&u4d0, u520);
    u5e8 = 1.0f;
    u5ec = 28.0f;
    u5f0 = u5e8;
    u5f4 = (u5ec - u5e8) / u5c4;
    u5e4 = 1.0f;
    M m(u4d0);
    func_001FA090(&m, 1.2f, 1.2f, 1.2f);
    func_002AF780(T16Mgr(), 0x85, &m, 0, 1);
}
