#include "common.h"
struct CC_001FA490 {
    u32 m[16];
    CC_001FA490(const void* src);
};
class Owner92EAC0 {
public:
    char pad0[0x4];
    u16 u4;
    char pad6[0x1C - 0x6];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    char pad20[0xCC - 0x20];
    f32 fCC;
    char padD0[0xA08 - 0xD0];
    f32 fA08;
};
struct T92EAC0 {
    char pad0[0x5C];
    f32 f5C;
    f32 f60;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948B20[];
Owner92EAC0* func_00164070(T92EAC0* s);
f32 func_001640A0(T92EAC0* s);
f32 func_001EC4E0(f32 v);
void func_0092CDD0(Owner92EAC0* o, f32 a, f32 b);
void func_001FA090(CC_001FA490* m, f32 x, f32 y, f32 z);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 id, CC_001FA490* mtx, s32 a, s32 b);
void func_00278AB0(Owner92EAC0* o);
}
inline void* GetMgr92EAC0() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948B20);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void EnmEggShackle_CStateBurst_vfunc05_ENM_DAY(T92EAC0* s) {
    Owner92EAC0* o = func_00164070(s);
    s->f5C += func_001EC4E0(func_001640A0(s));
    if (s->f5C > 0.0f) {
        f32 v = s->f60;
        v += o->fCC;
        o->fCC = v;
    }
    if (s->f5C > o->fA08) {
        func_0092CDD0(o, 0.1f, 1.0f);
        CC_001FA490 m(o->v24());
        func_001FA090(&m, 0.75f, 0.75f, 0.75f);
        func_002AF780(GetMgr92EAC0(), 5, &m, 0, 1);
        func_00278AB0(o);
        o->u4 |= 1;
    }
}
