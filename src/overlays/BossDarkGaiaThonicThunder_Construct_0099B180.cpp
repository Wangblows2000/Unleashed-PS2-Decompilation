#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001F94C0(void*);
struct CVector_KEEPER;
extern "C" CVector_KEEPER func_00984890(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER() { func_001F94C0(this); }
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
struct P2 { f32 f0; s32 u4; s32 u8; s32 uC; CVector_KEEPER v10; CVector_KEEPER v20; };
struct M { u8 b[0x40]; M(const M& o); M& operator=(const M& o); };
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_001FA0B0(void*, const void*);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" void func_001F9D70(void*, const CVector_KEEPER&);
extern "C" const M D_007C2DE0;
struct UnkA_0099B180 {
    char pad[0x1C];
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
struct UnkB_0099B180 { char pad[0x28]; virtual void b0(); };
struct CC_Enemy_2 : public UnkA_0099B180, public UnkB_0099B180 {
    char p4C[0x4D0 - 0x4C]; u8 m4D0[0x40]; u8 p510[0x10]; CVector_KEEPER v520; u8 p530[0x590 - 0x530];
    CC_Enemy_2(s32, f32, f32);
};
struct CC_DisplayerBase_2 { char b[0x2C]; CC_DisplayerBase_2(); };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void CMessageManager_Construct(void* obj);
extern "C" void CMessageManager_Destruct(void* obj, s32 flags);
extern "C" void func_00109F00(void*, s32, void*);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern void* D_00872D88;
extern s8 D_008744C0;
extern u8 D_0099F780[];
extern u8 D_0099F7E0[];
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F7F0[];
static inline void* Mgr2() {
    if (!D_00872D88) {
        if (!D_008744C0) {
            CMessageManager_Construct(D_0099F780);
            __register_global_object(D_0099F780, (void*)CMessageManager_Destruct, D_0099F7E0);
            D_008744C0 = 1;
        }
        D_00872D88 = D_0099F780;
    }
    return D_00872D88;
}
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_008744BC) {
            func_002AF3C0(D_0099F750);
            __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F7F0);
            D_008744BC = 1;
        }
        D_00873234 = D_0099F750;
    }
    return D_00873234;
}
struct Q { u8 b[0x40]; };
class BossDarkGaiaThonicThunder : public CC_Enemy_2 {
public:
    CC_DisplayerBase_2 o590; s32 u5BC; s32 u5C0; u8 p5C4[0x5D0 - 0x5C4];
    P2 p; s32 u600; u8 p604[0x610 - 0x604]; CVector_KEEPER v610; s32 p620; s32 u624; s32 u628; s32 p62C; s32 u630; s32 u634; u8 b638;
    BossDarkGaiaThonicThunder(const P2& src);
};
BossDarkGaiaThonicThunder::BossDarkGaiaThonicThunder(const P2& src) : CC_Enemy_2(0, 0.0f, 0.0f), u5BC(0), u5C0(0), p(src), b638(0) {
    func_00109F00(Mgr2(), 1, (UnkB_0099B180*)this);
    u634 = 1;
    u600 = 0;
    func_00984890(&v520, &p.v10);
    func_00984890(&v610, &p.v20);
    func_001FA490(m4D0, &D_007C2DE0);
    func_001FA0B0(m4D0, &v520);
    Q q;
    func_001FA490(&q, m4D0);
    func_001FA090(&q, 3.0f, 3.0f, 3.0f);
    func_001F9D70(&q, CVector_KEEPER(v520.x, 30.0f + v520.y, v520.z));
    u624 = func_002AF780(Mgr(), 0x9C, &q, 0, 1);
    func_001F9D70(&q, CVector_KEEPER(v520.x, 30.0f + v520.y, v520.z));
    func_001F9D70(&q, v520);
    u628 = func_002AF780(Mgr(), 0x9D, &q, 0, 1);
    u630 = 0;
}
