#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_00874300;
extern u8 D_00999A00[];
extern u8 D_00999C70[];
extern u8 D_0086C660[];
extern u8 D_0086C690[];
extern u8 D_0086C630[];
extern void* D_00872F48;
extern u8 D_0086C1D8[];
extern char D_00998DC0[];
extern char D_00998DC8[];
extern char D_00998DB0[];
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
            func_00539F80(D_00999A00, (void*)CMessageManager_Destruct, D_00999C70);
            D_00874300 = 1;
        }
        D_00872D88 = D_00999A00;
    }
    return D_00872D88;
}
struct R { f32 x, y, z, w; R(const R& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) {}
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
    SC& operator=(const SC& r) {
        Cnt* t = r.pi;
        if (t != pi) {
            if (t) ++t->use;
            Cnt* q = pi;
            if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } }
            pi = t;
        }
        return *this;
    }
};
struct SP { void* px; SC pn; };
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
W15RsFunction BossEggBeetleDice_CStateShoot_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE();
W15RsFunction BossEggBeetleDice_CStateRotate_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE();
W15RsFunction BossEggBeetleDice_CStateExplosion_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE();
SP func_001EDAF0(void*, s32);
SP func_001620C0(void*, const CO_0098D2F0_0098F3A0&, f32);
void func_00991660(void*);
void func_001F7BD0(void*, s32, s32);
}
static inline void play(char* p, const char* n) {
    CO_0098D2F0_0098F3A0 c(n);
    func_001620C0(p + 0x59C, c, 0.0f);
}
extern "C" char* BossEggBeetleDice_Construct_BEETLE(char* p) {
    Enemy_Construct2(p, 0, 0.0f, 0.0f);
    *(void**)(p + 0x1C) = D_0086C660;
    *(void**)(p + 0x48) = D_0086C690;
    *(u8*)(p + 0x590) = 0;
    *(s32*)(p + 0x594) = 0;
    *(s32*)(p + 0x598) = 0;
    char* m = p + 0x59C;
    CStateMachineBase_Construct(m);
    *(void**)m = D_0086C630;
    *(void**)(p + 0x60C) = D_0086C1D8;
    func_001F94C0(p + 0x600);
    *(void**)(p + 0x62C) = D_0086C1D8;
    func_001F94C0(p + 0x620);
    *(void**)(p + 0x63C) = D_0086C1D8;
    func_001F94C0(p + 0x630);
    *(void**)(p + 0x64C) = D_0086C1D8;
    func_001F94C0(p + 0x640);
    *(void**)(p + 0x65C) = D_0086C1D8;
    func_001F94C0(p + 0x650);
    *(void**)(p + 0x66C) = D_0086C1D8;
    func_001F94C0(p + 0x660);
    *(s32*)(p + 0x6A8) = 0;
    *(s32*)(p + 0x6AC) = 0;
    func_00109F00(Mgr1(), 1, (BB*)(SS*)p);
    void* g = func_001F7C90(1, 0x15);
    ((V370*)(p + 0x370))->v2(func_000FDA10(func_000FDA10(g, 0), 1)->u14);
    func_000DA520(p + 0x4B0, p + 0x370, func_000FDA10(g, 1));
    *(void**)(p + 0xE8) = p + 0x370;
    {
        SP t = func_001EDAF0(D_00872F48, 1);
        *(void**)(p + 0x594) = t.px;
        Cnt* n = t.pn.pi;
        if (n != *(Cnt**)(p + 0x598)) {
            if (n) ++n->use;
            Cnt* q = *(Cnt**)(p + 0x598);
            if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } }
            *(Cnt**)(p + 0x598) = n;
        }
    }
    ((W15RsMachine*)(p + 0x59C))->begin(p);
    func_00161CB0((W15RsMachine*)(p + 0x59C), CO_0098D2F0_0098F3A0(D_00998DC0), BossEggBeetleDice_CStateShoot_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE());
    func_00161CB0((W15RsMachine*)(p + 0x59C), CO_0098D2F0_0098F3A0(D_00998DC8), BossEggBeetleDice_CStateRotate_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE());
    func_00161CB0((W15RsMachine*)(p + 0x59C), CO_0098D2F0_0098F3A0(D_00998DB0), BossEggBeetleDice_CStateExplosion_MakeSharedPtr_BEETLE_MakeFunction0_BEETLE());
    func_00163B50((W15RsMachine*)(p + 0x59C));
    *(CC_00388D30**)(p + 0x720) = new CC_00388D30(0, 1);
    func_00991660(p);
    play(p, D_00998DC0);
    *(s32*)(p + 0x710) = -1;
    *(s32*)(p + 0x714) = 0xD1EAE;
    *(s32*)(p + 0x718) = -1;
    *(s32*)(p + 0x71C) = 0xE1EAE;
    func_001F7BD0(p, 2, 0x10003E8);
    return p;
}
