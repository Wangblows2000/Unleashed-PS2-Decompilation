#include "common.h"
class S {
public:
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[0x1C - 6];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(s32, s32, s32, f32);
    virtual void v27(); virtual void v28();
    virtual s32 v29();
    u8 p20[0xCC - 0x20]; f32 uCC;
};
struct T { u8 p0[0x5C]; f32 u5C; };
extern "C" {
extern void* D_008737E0;
S* func_00164070(T* t);
f32 func_001640A0(T* t);
void func_00475160(void* p);
}
extern "C" void BossDarkGaiaFirst_CStateDead_vfunc05_GAIA_1ST(T* t) {
    S* s = func_00164070(t);
    if (t->u5C == 0.0f) {
        if (s->v29()) {
            func_00475160(D_008737E0);
            s->v26(0xE, 0, 0, 0.2f);
            s->uCC = 1.0f;
            t->u5C = 151.0f;
        }
    } else {
        f32 d = func_001640A0(t);
        t->u5C -= d / 2.0f;
        if (t->u5C <= 0.0f) {
            s->unk4 |= 1;
        }
    }
}
