#include "common.h"
struct P { u8 p0[0xF0]; void* uF0; };
struct S {
    u8 p0[4]; u8 b0 : 3; u8 b3 : 1; u8 b4 : 4; u8 p1[0x18 - 5]; f32 f18; f32 f1C;
    u8 p2[0x78 - 0x20]; s32 u78; u8 p3[0x108 - 0x7C]; P* u108;
};
extern "C" {
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00872268;
extern u8 D_0087372C;
extern u8 D_00873730;
extern u8 D_00874C40[];
extern u8 D_00897CC0[];
extern char D_007FBC48[];
extern char D_007FBC50[];
extern char D_007FBBE0[];
extern char D_007FBBC0[];
extern char D_007FBDB0[];
extern char D_007FBDC0[];
extern char D_007FBDC8[];
void func_000E1670(void*);
void func_000E16E0(void*, s32);
void func_00539F80(void*, void*, void*);
u32* func_000E19A0(void*);
void func_00459360(S*);
void func_00459740(S*);
void MoveUpDownScenes_PlayIdle(S*);
s32 func_00217440(void*, const char*, const char*);
void func_002194A0(void* d, void* s, const char* a, const char* b, s32 n);
void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
f32 func_00459DC0(S*, f32);
void func_00217710(void*, const char*, const char*, f32);
}
static inline void* Mgr() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897CC0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs {
public:
    CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {}
    virtual void v0();
    char pad[0x4];
};
extern "C" void func_00459A80(S* s) {
    u32 fl = *func_000E19A0(Mgr());
    if (fl & 0x10) {
        func_00459360(s);
    } else if (fl & 0x20) {
        func_00459740(s);
    } else if (s->u78 < 0) {
        if (D_00872268) {
            s->b3 = 0;
            MoveUpDownScenes_PlayIdle(s);
        }
    } else {
        if (!func_00217440(s->u108->uF0, D_007FBC48, D_007FBBE0)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(s->u108->uF0, D_007FBC48, D_007FBBE0);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        if (!func_00217440(s->u108->uF0, D_007FBC50, D_007FBBE0)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(s->u108->uF0, D_007FBC50, D_007FBBE0);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
    if (D_0087372C) {
        f32 r = 360.0f * func_00459DC0(s, s->f18);
        func_00217710(s->u108->uF0, D_007FBBC0, D_007FBDB0, r);
        func_00217710(s->u108->uF0, D_007FBBC0, D_007FBDC0, r);
        func_00217710(s->u108->uF0, D_007FBBC0, D_007FBDC8, r);
        s->f1C = 360.0f * func_00459DC0(s, s->f18);
    } else if (D_00873730) {
        func_00217710(s->u108->uF0, D_007FBBC0, D_007FBDB0, -s->f1C);
        func_00217710(s->u108->uF0, D_007FBBC0, D_007FBDC0, -s->f1C);
        func_00217710(s->u108->uF0, D_007FBBC0, D_007FBDC8, -s->f1C);
    } else {
        func_00217710(s->u108->uF0, D_007FBBC0, D_007FBDB0, s->f1C);
        func_00217710(s->u108->uF0, D_007FBBC0, D_007FBDC0, s->f1C);
        func_00217710(s->u108->uF0, D_007FBBC0, D_007FBDC8, s->f1C);
    }
}
