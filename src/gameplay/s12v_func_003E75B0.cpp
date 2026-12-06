#include "common.h"
typedef f32 Col;
class CC_FadeAdaptor {
public:
    char pad[0x10];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(f32 k); virtual void v7(Col* c);
    CC_FadeAdaptor();
};
extern "C" void* func_000D6BD0(unsigned int n);
typedef CC_FadeAdaptor Fx;
extern "C" u8 D_0085D220[];
extern "C" void FadeAdaptor_Construct(void* p);
static inline Fx* MakeFx() {
    Fx* p;
    if ((p = (Fx*)func_000D6BD0(0x14)) != 0) {
        FadeAdaptor_Construct(p);
        *(void**)((char*)p + 0x10) = D_0085D220;
    }
    return p;
}
struct SndMgr { u8 u0; u8 pad[7]; void* u8p; };
struct Obj {
    char p0[0x194]; s32 st;
    char p1[0x474 - 0x198]; char res[0x8D8 - 0x474];
    u8 rest : 7; u8 flag : 1;
    char p2[0x8FC - 0x8D9]; s32 idx;
    char p3[0xA24 - 0x900]; s32 timer; Fx* fx;
};
extern "C" {
extern SndMgr* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00873594;
extern u8 D_00874A00[];
extern u8 D_008914B0[];
extern char D_007F4EC0[];
extern char D_007F4DF0[];
extern char D_007F4BF0[];
extern f32 D_00871F68;
extern f32 D_00871F6C;
s32 func_003E7AD0(Obj* s);
void func_00681230(char* buf, const char* fmt, ...);
s32 func_002173B0(void* r, char* name);
s32 func_00217530(void* r, char* name, char* ext);
void func_003DF3A0(Obj* s);
void* func_00364F90();
void func_00365470(void* m, s32 id);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C1FC0(void* p, s32 a, s32 b);
void func_002C07B0(void* p);
}
static inline SndMgr* Mgr() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008914B0);
            D_00872C2C = 1;
        }
        D_00873264 = (SndMgr*)D_00874A00;
    }
    return D_00873264;
}
extern "C" void func_003E75B0(Obj* s) {
    Col c1;
    Col c2;
    char buf[0x28];
    if (!func_003E7AD0(s)) return;
    switch (s->st) {
    case 1: {
        s32 tt[4] = {12, 13, 14, 15};
        func_00681230(buf, D_007F4EC0, s->idx + 1);
        if (D_00873594) {
            if (func_002173B0(s->res, buf)) {
                func_003DF3A0(s);
                func_00365470(func_00364F90(), tt[s->idx]);
            }
        } else {
            if (func_00217530(s->res, buf, D_007F4BF0)) {
                if (!s->flag) {
                    if (!s->fx) s->fx = MakeFx();
                    c1 = D_00871F68;
                    s->fx->v7(&c1);
                    s->fx->v6(0.5f);
                    s->fx->v4();
                    func_002C1FC0(Mgr()->u8p, 9, 0);
                    s->flag = 1;
                }
            }
            if (s->flag && s->timer <= 0) {
                func_00365470(func_00364F90(), tt[s->idx]);
                func_002C07B0(Mgr()->u8p);
            }
        }
        break;
    }
    case 2: {
        s32 tt[8] = {16, 17, 18, 19, 20, 21, 22, 23};
        func_00681230(buf, D_007F4DF0, s->idx + 1);
        if (D_00873594) {
            if (func_002173B0(s->res, buf)) {
                func_003DF3A0(s);
                func_00365470(func_00364F90(), tt[s->idx]);
            }
        } else {
            if (func_00217530(s->res, buf, D_007F4BF0)) {
                if (!s->flag) {
                    if (!s->fx) s->fx = MakeFx();
                    c2 = D_00871F6C;
                    s->fx->v7(&c2);
                    s->fx->v6(0.5f);
                    s->fx->v4();
                    func_002C1FC0(Mgr()->u8p, 9, 0);
                    s->flag = 1;
                }
            }
            if (s->flag && s->timer <= 0) {
                func_00365470(func_00364F90(), tt[s->idx]);
                func_002C07B0(Mgr()->u8p);
            }
        }
        break;
    }
    }
}
