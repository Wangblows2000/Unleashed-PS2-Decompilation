#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" f32 fabsf(f32);
struct M { char b[0x40]; };
struct Mg { u8 b[4]; };
extern Mg* D_00873234;
extern s8 D_008742FC;
extern Mg D_009999D0[];
extern u8 D_009999C0[];
extern "C" void func_002AF3C0(Mg*);
extern "C" void func_002AF400(Mg*, s32);
static inline Mg* Mgr() {
    if (!D_00873234) {
        if (!D_008742FC) {
            func_002AF3C0(D_009999D0);
            __register_global_object(D_009999D0, (void*)func_002AF400, D_009999C0);
            D_008742FC = 1;
        }
        D_00873234 = D_009999D0;
    }
    return D_00873234;
}
struct Cnt {
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC {
    Cnt* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) add(); }
    void add() { ++pi->use; }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP { void* px; SC pn; };
struct SPB { void* px; SC pn; SPB(const SP& r) : px(r.px), pn(r.pn) {} };
struct Z { char c; Z() : c(0) {} };
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class UnkVirt_0098A2F0 {
public:
    char pad[0x1C];
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5)
    virtual void v24(); virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 t);
    virtual void v27();
    virtual s32 v28();
    virtual void v29(); virtual void v30(); virtual void v31();
    virtual f32 v32();
    virtual f32 v33();
};
class O : public UnkVirt_0098A2F0 {
public:
    u8 p0[0x4D0 - 0x20]; u8 u4D0[0x594 - 0x4D0]; void* u594; u8 p1[0xCA0 - 0x598]; u8 uCA0[0xCF8 - 0xCA0]; s32 uCF8; s32 uCFC;
    u8 p2[0xD64 - 0xD00]; s32 uD64; u8 p3[0xD7C - 0xD68]; f32 fD7C; u8 p4[0xD8C - 0xD80]; s32 uD8C;
};
struct P;
struct Cam { u8 p0[0x34]; s32 u34; u8 p1[0x40 - 0x38]; u8 u40[0x40]; };
struct T { u8 p0[0x5C]; O* u5C; P* u60; s32 u64; s32 u68; };
extern "C" Cam* D_00872F48;
extern "C" char D_009978B0[];
extern "C" char D_00997860[];
extern "C" char D_00997890[];
extern "C" char D_009979F0[];
extern "C" char D_00997870[];
extern "C" char D_00997A30[];
extern "C" char D_00997900[];
extern "C" f32 D_008704E0;
extern "C" void func_00447460(P*, f32);
extern "C" void func_0039CCB0(void*, s32, M*, void*);
extern "C" s32 func_002AF780(Mg*, s32, M*, s32, s32);
extern "C" void func_002AFA80(Mg*, s32, M*, s32, s32);
extern "C" void func_002AFBD0(Mg*, s32);
extern "C" s32 func_002AF860(Mg*, s32);
extern "C" void func_001ECAC0(Cam*, f32, f32);
extern "C" s32 func_00988080(O*, s32, const char*);
extern "C" void func_00988330(O*, void*, s32, s32);
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_00987A10(O*, s32);
extern "C" SP Message_MsgFinishForwardAutoRunMode_BEETLE_MakeSharedPtr_BEETLE();
extern "C" SP Message_MsgEnablePlayerPad_BEETLE_MakeSharedPtr_BEETLE(const bool&);
extern "C" void* func_001ED750(Cam*, s32, s32);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, void*, SPB);
extern "C" void func_001ECC90(Cam*, s32);
extern "C" f32 func_001F7DE0();
extern "C" void func_001EE310(Cam*, f32);
extern "C" void func_001ECAA0(Cam*);
extern "C" void BossEggBeetle_CStateDie_vfunc05_BEETLE(T* s) {
    const char* tbl[11] = { D_009978B0, D_00997860, D_00997890, D_009979F0, D_009978B0, D_009978B0,
                            D_00997870, D_009978B0, D_00997A30, D_00997890, D_009978B0 };
    M m3;
    M m;
    O* q;
    f32 v = s->u5C->fD7C;
    if (fabsf(v) > 0.001f) {
        s->u5C->fD7C = v * D_008704E0;
        func_00447460(s->u60, s->u5C->fD7C);
    }
    q = s->u5C;
    func_0039CCB0(q->u594, q->uCF8, &m, q->u4D0);
    if (q->uCFC >= 0) func_002AFA80(Mgr(), q->uCFC, &m, 0, 0);
    func_001ECAC0(D_00872F48, 0.5f, 0.1f);
    switch (s->u5C->uD64) {
    case 0:
        func_00988080(s->u5C, 0, tbl[s->u68]);
        s->u5C->uD64 = 1;
        break;
    case 1:
        if (func_00988080(s->u5C, 3, 0)) {
            if (--s->u68 < 10) {
                q = s->u5C;
                M m2;
                func_0039CCB0(q->u594, q->uCF8, &m2, q->u4D0);
                if (q->uCFC < 0) q->uCFC = func_002AF780(Mgr(), 0x79, &m2, 0, 0);
                func_00988080(s->u5C, 0, tbl[s->u68]);
                func_00988330(s->u5C, (u8*)s->u5C + 0xF1C, 0, 1);
                s->u5C->uD64 = 2;
            } else {
                s->u5C->uD64 = 0;
            }
        }
        break;
    case 2:
        if (func_00988080(s->u5C, 3, 0)) {
            s32 n = --s->u68;
            if (n >= 0) func_00988080(s->u5C, 0, tbl[n]);
        }
        if (s->u5C->v28()) {
            func_001FA490(&m3, s->u5C->uCA0);
            func_001FA090(&m3, 3.0f, 3.0f, 3.0f);
            s->u64 = func_002AF780(Mgr(), 0x149, &m3, 0, 1);
            func_00987A10(s->u5C, 2);
            q = s->u5C;
            if (q->uCFC >= 0) {
                func_002AFBD0(Mgr(), q->uCFC);
                q->uCFC = -1;
            }
            func_00988330(s->u5C, (u8*)s->u5C + 0xF1C, 2, 0);
            InvokeTargetByIdWithFileLine((u8*)s->u5C + 0x20, D_00997900, 0x82A, func_001ED750(D_00872F48, 0, 0), Message_MsgFinishForwardAutoRunMode_BEETLE_MakeSharedPtr_BEETLE());
            bool b = false;
            InvokeTargetByIdWithFileLine((u8*)s->u5C + 0x20, D_00997900, 0x82D, func_001ED750(D_00872F48, 0, 0), Message_MsgEnablePlayerPad_BEETLE_MakeSharedPtr_BEETLE(b));
            func_00988330(s->u5C, (u8*)s->u5C + 0xF04, 0, 0);
            s->u5C->uD8C = 0;
            s->u5C->uD64 = 3;
        }
        break;
    case 3:
        if (!func_002AF860(Mgr(), s->u64)) {
            Cam* c0 = D_00872F48;
            c0->u34 = 1;
            func_001ECC90(c0, 0);
            func_001FA490(D_00872F48->u40, s->u5C->u4D0);
            Cam* c = D_00872F48;
            func_001EE310(c, func_001F7DE0());
            func_001ECAA0(D_00872F48);
            *(u16*)((u8*)s->u5C + 4) |= 1;
        }
        break;
    }
}
