#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_00874300;
extern u8 D_00999A00[];
extern u8 D_00999CE0[];
extern u8 D_0086C890[];
extern u8 D_0086C8C0[];
extern u8 D_0086C860[];
extern u8 D_0086C1D8[];
extern char D_00999160[];
extern char D_009991E0[];
extern char D_009991E8[];
extern char D_009991F0[];
extern char D_009991D0[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_00109F00(void* m, s32 a, void* b);
void Enemy_Construct2(void* p, s32 a, f32 x, f32 y);
void CStateMachineBase_Construct(void* p);
void func_001F94C0(void* p);
void func_001F9760(void* p, const void* q);
void* func_000D6BD0(u32 n);
}
static inline void* Mgr1() {
    if (!D_00872D88) {
        if (!D_00874300) {
            CMessageManager_Construct(D_00999A00);
            func_00539F80(D_00999A00, (void*)CMessageManager_Destruct, D_00999CE0);
            D_00874300 = 1;
        }
        D_00872D88 = D_00999A00;
    }
    return D_00872D88;
}
struct R { f32 x, y, z, w; R(const R& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct CO_0098D2F0_0098F3A0 {
    char pad[0xC];
    CO_0098D2F0_0098F3A0(const char* s);
    ~CO_0098D2F0_0098F3A0();
};
union W15RsAny { void* obj_ptr; void (*func_ptr)(); };
typedef void (*W15RsManager)(W15RsAny& in, W15RsAny& out, s32 op);
struct W15RsVtable { W15RsManager manager; void* invoker; };
struct W15RsFunction {
    W15RsVtable* vtable;
    W15RsAny functor;
    u8 unk8[0x18];
    ~W15RsFunction() {
        if (vtable) {
            if (vtable->manager) vtable->manager(functor, functor, 1);
            vtable = 0;
        }
    }
};
struct W15RsMachine {
    virtual void v0();
    virtual void v1();
    virtual void begin(void* owner);
};
struct V370 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void* a);
};
struct X { u8 p[0x14]; void* u14; };
struct CC_00388D30 {
    char pad[8];
    CC_00388D30(s32 a, s32 b);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
extern "C" {
void* func_001F7C90(s32, s32);
X* func_000FDA10(void*, s32);
void func_000DA520(void*, void*, X*);
R func_001F8BE0(const void*, const void*);
void func_00278BB0(void*, const R*);
void func_00278B40(void*, const void*);
void func_00161CB0(W15RsMachine* m, const CO_0098D2F0_0098F3A0& name, const W15RsFunction& f);
void func_00163B50(W15RsMachine* m);
W15RsFunction BossEggBeetleMissile_CStateFire_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE();
W15RsFunction BossEggBeetleMissile_CStateReady_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE();
W15RsFunction BossEggBeetleMissile_CStateStart_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE();
W15RsFunction BossEggBeetleMissile_CStateExplosion_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE();
}
extern "C" char* BossEggBeetleMissile_Construct_BEETLE(char* p, void* owner, const void* pos, const void* rot, s32 mode, s32 n) {
    Enemy_Construct2(p, 0, 0.0f, 0.0f);
    *(void**)(p + 0x1C) = D_0086C890;
    *(void**)(p + 0x48) = D_0086C8C0;
    *(u8*)(p + 0x590) = 0;
    *(void**)(p + 0x594) = owner;
    *(s32*)(p + 0x598) = 0;
    *(s32*)(p + 0x59C) = 0;
    char* m = p + 0x5A0;
    CStateMachineBase_Construct(m);
    *(void**)m = D_0086C860;
    *(void**)(p + 0x60C) = D_0086C1D8;
    func_001F9760(p + 0x600, rot);
    *(void**)(p + 0x61C) = D_0086C1D8;
    *(s32*)(p + 0x610) = 0;
    *(s32*)(p + 0x614) = 0;
    *(s32*)(p + 0x618) = 0;
    *(s32*)(p + 0x620) = 0;
    *(void**)(p + 0x7EC) = D_0086C1D8;
    *(s32*)(p + 0x7E0) = 0;
    *(s32*)(p + 0x7E4) = 0;
    *(s32*)(p + 0x7E8) = 0;
    *(s32*)(p + 0x7F0) = 0;
    *(s32*)(p + 0x7F8) = n;
    *(void**)(p + 0x80C) = D_0086C1D8;
    func_001F94C0(p + 0x800);
    *(void**)(p + 0x81C) = D_0086C1D8;
    func_001F94C0(p + 0x810);
    *(s32*)(p + 0x820) = 0;
    *(s32*)(p + 0x824) = 1;
    *(f32*)(p + 0x840) = 60.0f;
    func_00109F00(Mgr1(), 1, (BB*)(SS*)p);
    void* g = func_001F7C90(1, 0x15);
    ((V370*)(p + 0x370))->v2(func_000FDA10(func_000FDA10(g, 0), 2)->u14);
    func_000DA520(p + 0x4B0, p + 0x370, func_000FDA10(g, 1));
    *(void**)(p + 0xE8) = p + 0x370;
    *(s32*)(p + 0x7F4) = *(s32*)(*(char**)(*(char**)(p + 0x594) + 0x994) + 0x7C);
    switch (mode) {
    case 0: *(f32*)(p + 0x7D8) = 4.0f; break;
    case 1: *(f32*)(p + 0x7D8) = 2.5f; break;
    case 2: *(f32*)(p + 0x7D8) = 1.0f; break;
    }
    R q = func_001F8BE0(D_00999160, rot);
    func_00278BB0(p, &q);
    func_00278B40(p, pos);
    ((W15RsMachine*)(p + 0x5A0))->begin(p);
    func_00161CB0((W15RsMachine*)(p + 0x5A0), CO_0098D2F0_0098F3A0(D_009991E0), BossEggBeetleMissile_CStateFire_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE());
    func_00161CB0((W15RsMachine*)(p + 0x5A0), CO_0098D2F0_0098F3A0(D_009991E8), BossEggBeetleMissile_CStateReady_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE());
    func_00161CB0((W15RsMachine*)(p + 0x5A0), CO_0098D2F0_0098F3A0(D_009991F0), BossEggBeetleMissile_CStateStart_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE());
    func_00161CB0((W15RsMachine*)(p + 0x5A0), CO_0098D2F0_0098F3A0(D_009991D0), BossEggBeetleMissile_CStateExplosion_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE());
    func_00163B50((W15RsMachine*)(p + 0x5A0));
    *(CC_00388D30**)(p + 0x844) = new CC_00388D30(0, 1);
    return p;
}
