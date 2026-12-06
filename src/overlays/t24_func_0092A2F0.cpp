#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void CMessageManager_Construct(void* obj);
extern "C" void CMessageManager_Destruct(void* obj, s32 flags);
extern "C" void func_00109F00(void* mgr, s32 a, void* p);
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_00948AD0[];
static inline void* T24Mgr3() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            __register_global_object(D_00948130, (void*)CMessageManager_Destruct, D_00948AD0);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
extern "C" void func_001FA490(void* d, const void* s);
extern "C" u8 D_007C2DE0[];
struct MI92A2F0 { u8 b[0x40]; MI92A2F0() { func_001FA490(this, D_007C2DE0); } };
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct Q92A2F0 { f32 x, y, z, w; };
struct CC_00388D30 { char b[0x10]; CC_00388D30(s32 a, s32 b); };
class UnkX_0092A2F0 {
public:
    char pad[0x1C];
    virtual ~UnkX_0092A2F0();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
class UnkB2_0092A2F0 { public: char pad[0x28]; virtual void w0(); };
class CC_Enemy_2 : public UnkX_0092A2F0, public UnkB2_0092A2F0 {
public:
    CC_Enemy_2(s32 a, f32 b, f32 c);
};
extern "C" CVector_ENM_DAY func_001F9D00(void* m);
extern "C" Q92A2F0 func_001F8B90(void* m);
extern "C" void func_00278B40(void* self, const CVector_ENM_DAY& v);
extern "C" void func_00278BB0(void* self, Q92A2F0* q);
extern "C" void func_0092A660(void* self);
extern "C" void func_0092A6F0(void* self, s32 a);
class CThunderSword : public CC_Enemy_2 {
public:
    char p0[0x4D0 - 0x4C];
    u8 u4d0[0x40];
    char p1[0x590 - 0x510];
    u8 u590;
    s32 u594;
    s32 u598;
    s32 u59c;
    s32 u5a0;
    s32 u5a4;
    s32 u5a8;
    s32 u5ac;
    s32 u5b0;
    s32 u5b4;
    s32 u5b8;
    char p2[0x5C0 - 0x5BC];
    MI92A2F0 m5c0;
    CC_00388D30 m600;
    CThunderSword(s32 a, void* m, s32 b, s32 c, s32 d);
    virtual ~CThunderSword();
};
CThunderSword::CThunderSword(s32 a, void* m, s32 b, s32 c, s32 d)
    : CC_Enemy_2(0, 1.0f, 0.0f), u590(0), u594(0), u598(0), u59c(c), u5a0(1), u5a4(1), u5a8(0),
      u5ac(a), u5b0(b), u5b8(0), m600(0, 1) {
    func_00109F00(T24Mgr3(), 1, (UnkB2_0092A2F0*)this);
    func_00278B40(this, func_001F9D00(m));
    func_00278BB0(this, &func_001F8B90(m));
    func_001FA490(u4d0, m);
    func_0092A660(this);
    func_0092A6F0(this, d);
}
