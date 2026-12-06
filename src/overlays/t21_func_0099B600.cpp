#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_00874354;
extern u8 D_009A6480[];
extern u8 D_009A68A0[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_00109F00(void* m, s32 a, void* b);
s32 func_001F7DA0(s32 n);
f32 func_003D8810(void* p);
void func_003D87F0(void* p, f32 v);
void func_003D8790(void* p, s32 v);
void func_003D8750(void* p);
}
static inline void* Mgr1() {
    if (!D_00872D88) {
        if (!D_00874354) {
            CMessageManager_Construct(D_009A6480);
            func_00539F80(D_009A6480, (void*)CMessageManager_Destruct, D_009A68A0);
            D_00874354 = 1;
        }
        D_00872D88 = D_009A6480;
    }
    return D_00872D88;
}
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
    u8 p24[0x1AC - 0x24]; u8 u1AC[0x1F4 - 0x1AC]; u8 u1F4[0x298 - 0x1F4]; s32 u298;
};
extern "C" void func_0099BD40(S* s, s32 f);
extern "C" void func_0099BEC0(S* s, s32 f);
extern "C" void func_0099BFE0(S* s, s32 f);
extern "C" s32 func_0099C580(S* s, s32 a, s32 b, s32 c);
extern "C" void func_0099B600(S* s) {
    func_00109F00(Mgr1(), 1, (BB*)s);
    s32 f = func_001F7DA0(5);
    func_0099BD40(s, f);
    func_0099BEC0(s, f);
    func_0099BFE0(s, f);
    func_003D87F0(s->u1AC, func_003D8810(s->u1AC));
    func_003D8790(s->u1AC, 1);
    func_003D8750(s->u1AC);
    func_003D87F0(s->u1F4, func_003D8810(s->u1F4));
    func_003D8790(s->u1F4, 1);
    func_003D8750(s->u1F4);
    s->u298 = func_0099C580(s, 0x131FAE, 0, -1);
    s->v19(4, 2000);
}
