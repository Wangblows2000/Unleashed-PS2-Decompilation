#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 id);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern void* D_00873234;
extern s8 D_008743B8;
extern u8 D_0098DC90[];
extern u8 D_0098DC80[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_008743B8) {
            func_002AF3C0(D_0098DC90);
            __register_global_object(D_0098DC90, (void*)func_002AF400, D_0098DC80);
            D_008743B8 = 1;
        }
        D_00873234 = D_0098DC90;
    }
    return D_00873234;
}
struct CVector_RAYBIRD {
    f32 x, y, z;
    CVector_RAYBIRD(const CVector_RAYBIRD& o);
    virtual ~CVector_RAYBIRD() {}
};
extern "C" void func_001F9760(CVector_RAYBIRD*, const CVector_RAYBIRD*);
inline CVector_RAYBIRD::CVector_RAYBIRD(const CVector_RAYBIRD& o) { func_001F9760(this, &o); }
struct Mat { u8 b[0x40]; };
struct Cnt {
    long use_count_;
    long weak_count_;
    virtual ~Cnt();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct SC {
    Cnt* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) add(); }
    void add() { ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
};
struct SPB {
    void* px;
    SC pn;
    SPB(const SP& r) : px(r.px), pn(r.pn) {}
};
struct G2 { u8 p[0x34]; s32 w34; u8 pp[8]; Mat m40; u8 p2[0xD0 - 0x80]; CVector_RAYBIRD vD0; };
extern "C" G2* D_00872F48;
extern "C" u8 D_0098D080[];
extern "C" u8 D_0098D040[];
struct S {
    u8 p0[4]; u16 h4; u8 p1[0x20 - 6]; u8 u20[0x4D0 - 0x20]; u8 u4D0[0x594 - 0x4D0]; void* w594; u8 pz[0x9A0 - 0x598];
    s32 w9A0; u8 p2[0x9B4 - 0x9A4]; f32 f9B4; f32 f9B8; u8 p3[0x9C0 - 0x9BC];
    u8 u9C0[0x10]; u8 u9D0[0x10]; u8 p5[0xAB0 - 0x9E0]; s32 wAB0; f32 fAB4; f32 fAB8; u8 p6[0xAC0 - 0xABC]; s32 wAC0;
    u8 p8[0xBC0 - 0xAC4]; CVector_RAYBIRD vBC0; u8 uBD0[0xC08 - 0xBD0]; s32 wC08; s32 wC0C; u8 p9[0xC60 - 0xC10]; s32 wC60[3];
};
extern "C" CVector_RAYBIRD func_00985180(const void*, const void*);
extern "C" CVector_RAYBIRD func_009861C0(const void*, const void*);
extern "C" CVector_RAYBIRD func_009861D0(const void*, const void*);
extern "C" CVector_RAYBIRD func_009860F0(const void*, f32);
extern "C" CVector_RAYBIRD func_00989490(const void*, f32);
extern "C" f32 func_001EC4E0(f32);
extern "C" SP Message_MsgFinishForwardAutoRunMode_RAYBIRD_MakeSharedPtr_RAYBIRD();
extern "C" SP Message_MsgEnablePlayerPad_RAYBIRD_MakeSharedPtr_RAYBIRD(const bool&);
extern "C" s32 func_001ED750(void*, s32, s32);
extern "C" void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SPB e);
extern "C" void func_0039CCF0(void*, void*, Mat*, void*);
extern "C" void func_001FA090(Mat*, f32, f32, f32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_001ECAA0(void*);
extern "C" void func_009863C0(Mat*, S*, CVector_RAYBIRD, CVector_RAYBIRD);
extern "C" void func_001ECC90(void*, s32);
extern "C" void func_001FA490(Mat*, const Mat*);
extern "C" f32 func_001F7DE0();
extern "C" void func_001EE310(void*, f32);
inline void StopAll(S* s) {
    if (s->wC0C >= 0) {
        func_002AFBD0(mgr(), s->wC0C);
        s->wC0C = -1;
    }
    if (s->wC08 >= 0) {
        func_002AFBD0(mgr(), s->wC08);
        s->wC08 = -1;
    }
    for (s32 i = 0; i < 3; i++) {
        s32* p = &s->wC60[i];
        if (*p >= 0) {
            func_002AFBD0(mgr(), *p);
            *p = -1;
        }
    }
}
extern "C" void func_0098A3F0(S* s) {
    bool z;
    switch (s->w9A0) {
    case 0:
        if (s->f9B4 < s->f9B8) {
            func_00985180(s->uBD0, &func_009861D0(&func_00989490(&func_009860F0(&func_009861C0(s->u9D0, s->u9C0), s->f9B4), s->f9B8), s->u9C0));
        } else {
            s->wAB0 = 1;
            InvokeTargetByIdWithFileLine(s->u20, D_0098D080, 0x802, func_001ED750(D_00872F48, 0, 0), Message_MsgFinishForwardAutoRunMode_RAYBIRD_MakeSharedPtr_RAYBIRD());
            z = false;
            InvokeTargetByIdWithFileLine(s->u20, D_0098D080, 0x402, func_001ED750(D_00872F48, 0, 0), Message_MsgEnablePlayerPad_RAYBIRD_MakeSharedPtr_RAYBIRD(z));
            if (s->wC08 >= 0) {
                func_002AFBD0(mgr(), s->wC08);
                s->wC08 = -1;
            }
            Mat x;
            func_0039CCF0(s->w594, D_0098D040, &x, s->u4D0);
            func_001FA090(&x, 3.0f, 3.0f, 3.0f);
            func_002AF780(mgr(), 0x149, &x, 0, 1);
            func_002C5C30(0x20A9, 0, 0, 0);
            s->f9B4 = 0.0f;
            s->f9B8 = 2.0f;
            s->w9A0++;
            StopAll(s);
            func_001ECAA0(D_00872F48);
            s->wAC0 = 0;
        }
        break;
    case 1:
        if (s->f9B4 >= s->f9B8) {
            Mat m;
            func_009863C0(&m, s, D_00872F48->vD0, s->vBC0);
            G2* g0 = D_00872F48;
            g0->w34 = 1;
            func_001ECC90(g0, 0);
            func_001FA490(&D_00872F48->m40, &m);
            G2* g = D_00872F48;
            f32 t = func_001F7DE0();
            func_001EE310(g, t);
            s->h4 |= 1;
            return;
        }
        break;
    }
    s->f9B4 += func_001EC4E0(s->fAB8);
}
