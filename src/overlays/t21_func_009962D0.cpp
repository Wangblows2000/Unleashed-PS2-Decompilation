#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_00874354;
extern u8 D_009A6480[];
extern u8 D_009A67C8[];
extern void* D_00873234;
extern s8 D_00874350;
extern u8 D_009A6450[];
extern u8 D_009A67B8[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_00109F00(void* m, s32 a, void* b);
s32 func_002AF780(void* m, s32 id, void* mat, s32 a, s32 b);
void func_001FA490(void* d, const void* s);
void func_001FA0D0(void* m, f32 x, f32 y, f32 z);
void func_001FA090(void* m, f32 x, f32 y, f32 z);
void func_002F39C0(void* p);
void* func_000D6BD0(u32 n);
}
static inline void* Mgr1() {
    if (!D_00872D88) {
        if (!D_00874354) {
            CMessageManager_Construct(D_009A6480);
            func_00539F80(D_009A6480, (void*)CMessageManager_Destruct, D_009A67C8);
            D_00874354 = 1;
        }
        D_00872D88 = D_009A6480;
    }
    return D_00872D88;
}
static inline void* Mgr2() {
    if (!D_00873234) {
        if (!D_00874350) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A67B8);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
struct CC_002F3960 {
    u8 b;
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
    CC_002F3960();
};
struct CO_00996490_00993500 {
    void* p;
    s32 c;
    CO_00996490_00993500(CC_002F3960* q);
    ~CO_00996490_00993500();
};
extern "C" void func_00994040(CO_00996490_00993500* a, void* b);
struct M { u8 b[0x40]; };
class V {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32 a, s32 b);
};
struct BB { s32 x; };
class S : public V, public BB {
public:
    u8 p24[0xC0 - 0x24]; u8 uC0[0x40];
    u8 p100[0x210 - 0x100]; s32 u210;
    u8 p214[0x25C - 0x214]; void* u25C;
};
extern "C" void func_009967A0(S* s);
extern "C" void func_00996860(S* s);
extern "C" void func_00996A50(S* s);
extern "C" void func_009962D0(S* s) {
    func_00109F00(Mgr1(), 1, (BB*)s);
    func_009967A0(s);
    func_00996860(s);
    func_00996A50(s);
    M m;
    func_001FA490(&m, s->uC0);
    func_001FA0D0(&m, 0.0f, 2.0f, 0.0f);
    func_001FA090(&m, 0.5f, 0.5f, 0.5f);
    s->u210 = func_002AF780(Mgr2(), 0x92, &m, 0, 0);
    {
        CO_00996490_00993500 t(new CC_002F3960);
        func_00994040(&t, &s->u25C);
    }
    func_002F39C0(s->u25C);
    s->v19(2, 2000);
}
