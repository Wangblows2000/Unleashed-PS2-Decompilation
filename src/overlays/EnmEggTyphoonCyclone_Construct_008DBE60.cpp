#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void CMessageManager_Construct(void* obj);
extern "C" void CMessageManager_Destruct(void* obj, s32 flags);
extern "C" void func_00109ED0(void* mgr, void* p);
extern "C" void TMainTask_Construct(void* obj);
extern "C" void TMainTask_Destruct(void* obj, s32 flags);
extern "C" s32 func_000E5540(void* mgr, s32 a);
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_00948590[];
extern void* D_00872CD8;
extern s8 D_00873FAC;
extern u8 D_009484D0[];
extern u8 D_00948580[];
static inline void* T24Mgr3() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            __register_global_object(D_00948130, (void*)CMessageManager_Destruct, D_00948590);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
static inline void* T24Mgr4() {
    if (!D_00872CD8) {
        if (!D_00873FAC) {
            TMainTask_Construct(D_009484D0);
            __register_global_object(D_009484D0, (void*)TMainTask_Destruct, D_00948580);
            D_00873FAC = 1;
        }
        D_00872CD8 = D_009484D0;
    }
    return D_00872CD8;
}
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001FA090(void* m, f32 x, f32 y, f32 z);
extern "C" u8 D_0093BA78[];
struct CC_DisplayerBase_2 { char b[0x2C]; CC_DisplayerBase_2(); };
extern "C" void func_000D2990(CC_DisplayerBase_2* p, void* owner, s32 a, void* b, s32 c);
class UnkX_008DBE60 {
public:
    char pad[0x1C];
    virtual ~UnkX_008DBE60();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
class UnkB2_008DBE60 { public: char pad[0x28]; virtual void w0(); };
class CC_CGameObject3D : public UnkX_008DBE60, public UnkB2_008DBE60 {
public:
    CC_CGameObject3D(s32 a);
};
extern "C" s32 func_0010BB70(UnkB2_008DBE60* p);
class EnmEggTyphoonCyclone : public CC_CGameObject3D {
public:
    char p0[0x50 - 0x4C];
    u8 u50;
    char p1[0x60 - 0x51];
    u8 u60[0x40];
    f32 ua0;
    s32 ua4;
    CC_DisplayerBase_2 ma8;
    f32 ud4;
    f32 ud8;
    s32 udc;
    EnmEggTyphoonCyclone(void* m, s32* out, f32 a, f32 b);
    virtual ~EnmEggTyphoonCyclone();
};
EnmEggTyphoonCyclone::EnmEggTyphoonCyclone(void* m, s32* out, f32 a, f32 b)
    : CC_CGameObject3D(func_000E5540(T24Mgr4(), 7)), u50(0), ua0(-1.0f), ua4(-1), ud4(a), ud8(b), udc(0) {
    func_00109ED0(T24Mgr3(), (UnkB2_008DBE60*)this);
    *out = func_0010BB70(&(UnkB2_008DBE60&)*this);
    func_001FA490(u60, m);
    func_001FA090(u60, 3.0f, 3.0f, 3.0f);
    func_000D2990(&ma8, this, 2, D_0093BA78, 0x10003E8);
}
