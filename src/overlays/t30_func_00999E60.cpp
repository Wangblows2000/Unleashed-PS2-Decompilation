#include "common.h"
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual s32 v28();
};
class O : public B {
public:
    u8 p0[0x99C - 0x20]; s32 u99C; u8 p1[0xCE0 - 0x9A0]; s32 uCE0; s32 uCE4; u8 p2[0x11F4 - 0xCE8]; s32 u11F4; u8 p3[0x1224 - 0x11F8]; s32 u1224; u8 p4[0x128C - 0x1228]; s32 u128C;
    void func_00993DB0(); void func_00993770(); void func_00994260(); void func_00995B30();
    void func_00996C90(); void func_00996CA0(); void func_00997B30(); void func_00997440();
    void func_00998240(); void func_009986F0(); void func_009997D0(); void func_00999E30();
    void func_0099A2A0(); void func_0099A7E0();
};
typedef void (O::*PM)();
struct Ent { PM a; PM b; };
static inline void ChangeState(O* s, s32 st) {
    Ent tab[12] = {
        { &O::func_00993DB0, &O::func_00993770 },
        { &O::func_00994260, &O::func_00993770 },
        { &O::func_00995B30, &O::func_00996C90 },
        { &O::func_00996CA0, &O::func_00993770 },
        { &O::func_00997B30, &O::func_00993770 },
        { &O::func_00997440, &O::func_00993770 },
        { &O::func_00998240, &O::func_00993770 },
        { &O::func_009986F0, &O::func_00993770 },
        { &O::func_009997D0, &O::func_00993770 },
        { &O::func_00999E30, &O::func_00993770 },
        { &O::func_0099A2A0, &O::func_00993770 },
        { &O::func_0099A7E0, &O::func_00993770 },
    };
    s32 cur = s->uCE0;
    s->uCE4 = cur;
    (s->*tab[cur].b)();
    s->uCE0 = st;
    s->u99C = 0;
    (s->*tab[s->uCE0].a)();
}
extern "C" void func_00987A10(O*);
extern "C" s32 func_0098B310(O*);
extern "C" void func_00987DA0(O*, s32, s32);
extern "C" void func_00279210(O*, s32);
extern "C" void func_00999E60(O* s) {
    func_00987A10(s);
    if (func_0098B310(s)) {
        s->u11F4 = 1;
        if (s->u1224 == 0) {
            func_00279210(s, 0);
            s->u128C = 0;
            ChangeState(s, 1);
        } else {
            func_00987DA0(s, 4, 8);
        }
    }
}
