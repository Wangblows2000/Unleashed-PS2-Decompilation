#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_008743B4;
extern u8 D_0098DA70[];
extern u8 D_0098DA58[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
s32 func_002C5D30(s32, void*, s32, s32, f32);
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_008743B4) {
            func_002C2510(D_0098DA70);
            func_00539F80(D_0098DA70, (void*)func_002C2570, D_0098DA58);
            D_008743B4 = 1;
        }
        D_00873264 = (Mgr1*)D_0098DA70;
    }
    return D_00873264;
}
inline void Stop(s32 id) {
    Mgr1* m = GetMgr1();
    if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
}
extern "C" void func_001FA490(void*, const void*);
struct CVector_RAYBIRD { f32 x, y, z; CVector_RAYBIRD(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector_RAYBIRD() {} };
struct P { f32 x, y, z; P(const CVector_RAYBIRD& v) : x(v.x), y(v.y), z(v.z) {} };
struct M { u8 b[0x40]; M() {} M(const M& o) { func_001FA490(this, &o); } };
struct Q { u8 p[0x424]; s32 w424; };
struct E { u8 p[0x5C]; Q* p5C; u8 p2[0x240 - 0x60]; M m240; };
struct Arr {
    char p[0xC]; E** data; u32 n;
    E* get(const u32& i) { bool ok = data != 0 && i < n; if (ok) return data[i]; return 0; }
    E* front() { bool ok = data != 0; if (ok) ok = n != 0; if (ok) return data[0]; return 0; }
};
struct F { f32 v; f32 w; F(f32 a, f32 b) : v(a), w(b) {} };
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->use++; }
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SPD { void* px; SC pn; };
struct SP { void* px; SC pn; SP(const SPD& o) : px(o.px), pn(o.pn) {} };
struct Mo { u8 p[0x70]; f32 f70; };
struct G { u8 p[0x6F8]; void* p6F8; };
struct S_B { u8 unk0[0x1c]; };
struct S : S_B {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(f32 f, s32 a, s32 b, s32 c);
    virtual void v27();
    virtual s32 v28();
    u8 p0[0xC8 - 0x20]; f32 fC8; u8 pq[0x4D0 - 0xCC]; u8 u4D0[0x9A0 - 0x4D0];
    s32 w9A0; u8 p2[0x9B4 - 0x9A4]; f32 f9B4; f32 f9B8; u8 p3[0x9E4 - 0x9BC];
    f32 f9E4, f9E8, f9EC, f9F0, f9F4, f9F8, f9FC, fA00; u8 p4[0xA40 - 0xA04]; f32 fA40; u8 p5[0xAB8 - 0xA44];
    f32 fAB8; u8 p6[0xAC4 - 0xABC]; Mo* wAC4; Arr aAC8; u8 p7[0xC6C - 0xADC]; s32 wC6C; u8 p8[0xC78 - 0xC70];
    s32 wC78; f32 fC7C, fC80, fC84, fC88; s32 wC8C; s32 wC90; s32 wC94; s32 wC98;
};
extern void* D_00872F48;
extern G* D_00872CE8;
extern "C" u8 D_0098D080[];
extern "C" void func_0048AFA0(Q*, s32, f32, f32);
extern "C" CVector_RAYBIRD func_001F9D00(const void*);
extern "C" CVector_RAYBIRD func_009861C0(const void*, const void*);
extern "C" void func_001F9D70(M*, const CVector_RAYBIRD*);
extern "C" void func_001F9F50(M*, s32);
extern "C" void func_0048C370(E*, M*, s32, f32);
extern "C" void func_0048D490(M*, void*, u32, s32, s32);
extern "C" void func_00987F80(S*);
extern "C" s64 func_00688688(f32);
extern "C" s32 func_00539600(s64, s64);
extern "C" s64 D_0086FFF0;
extern "C" s32 func_0038A810();
extern "C" SPD Message_MsgEnablePlayerPad_RAYBIRD_MakeSharedPtr_RAYBIRD(const u8&);
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" void InvokeTargetByIdWithFileLine(void*, void*, s32, void*, SP);
extern "C" void func_00298E00(void*, s32, F);
extern "C" void func_00298C50(void*, s32, s32);
extern "C" void func_00986960(S*);
extern "C" void func_00447FE0(Mo*, s32, s32, f32);
extern "C" void func_00988050(S*);
extern "C" f32 func_001EC4E0(f32);
static inline bool busy(E* e) { if (e->p5C) return e->p5C->w424 != 2; return false; }
static inline void upd4(S* s, s32 i) {
    M m;
    func_0048D490(&m, &s->aAC8, i, 0, 0);
    func_001F9D70(&m, &func_001F9D00(&m));
    func_0048C370(s->aAC8.get(i), &m, 0, 1.5f);
}
static inline void UpdSnd(S* s) {
    s32 snd;
    if (func_00539600(func_00688688(s->fC8 / s->fA40), D_0086FFF0)) {
        snd = 0x20AE;
    } else {
        snd = 0x120AE;
    }
    if (s->wC98 != snd) {
        s32 id = s->wC90;
        if (id >= 0) {
            Stop(id);
            s->wC90 = -1;
        }
        if (snd != -1) {
            P p = func_001F9D00(s->u4D0);
            s->wC90 = func_002C5D30(snd, &p, 0, 0, 0.0f);
        }
        s->wC98 = snd;
    }
}
extern "C" void func_00987850(S* s) {
    switch (s->w9A0) {
    case 0:
        if (!(s->f9B4 < s->f9B8)) {
            for (u32 i = 0; i < s->aAC8.n; i++) {
                E* e = s->aAC8.get(i);
                if (e->p5C) func_0048AFA0(e->p5C, 1, 0.0f, 1.0f);
            }
            s->w9A0++;
        }
        break;
    case 1:
        if (!busy(s->aAC8.front())) {
            for (s32 i = 0; i < s->aAC8.n; i++) {
                E* e = s->aAC8.get(i);
                M m(e->m240);
                func_001F9D70(&m, &func_009861C0(&func_001F9D00(&m), &CVector_RAYBIRD(0.0f, 0.0f, 90.0f)));
                if (i % 2) func_001F9F50(&m, 0xB6);
                else func_001F9F50(&m, -0xB6);
                func_0048C370(e, &m, 1, 4.0f);
            }
            s->f9B4 = 0.0f;
            s->f9B8 = 2.0f;
            s->w9A0++;
        }
        break;
    case 2:
        if (!(s->f9B4 < s->f9B8)) {
            s->f9E4 = s->fC80;
            s->f9E8 = 1.0f;
            s->f9EC = s->fC7C;
            s->f9F0 = 0.0f;
            s->f9F4 = s->fC84;
            s->f9F8 = 1.0f;
            s->f9FC = s->fC88;
            s->fA00 = 0.7f;
            s->f9B4 = 0.0f;
            s->f9B8 = 1.0f;
            s->w9A0++;
        }
        break;
    case 3:
        func_00987F80(s);
        if (!(s->f9B4 < s->f9B8)) {
            s->f9E4 = s->fC80;
            s->f9E8 = 2.0f;
            s->f9EC = s->fC7C;
            s->f9F0 = 90.0f;
            s->f9F4 = s->fC84;
            s->f9F8 = 1.2f;
            s->f9FC = s->fC88;
            s->fA00 = 0.9f;
            s->f9B4 = 0.0f;
            s->f9B8 = 1.0f;
            s->w9A0++;
        }
        break;
    case 4:
        func_00987F80(s);
        if (!(s->f9B4 < s->f9B8)) {
            for (s32 i = 0; i < s->aAC8.n; i++) upd4(s, i);
            s->v26(0.2f, 9, 0, 0);
            UpdSnd(s);
            s->w9A0++;
        }
        break;
    case 5:
        if (s->v28()) {
            s->v26(0.2f, 0x11, 1, 0);
            s->w9A0++;
        }
        break;
    default:
        if (func_0038A810()) {
            u8 tag = 1;
            InvokeTargetByIdWithFileLine((u8*)s + 0x20, D_0098D080, 0x402, func_001ED750(D_00872F48, 0, 0), Message_MsgEnablePlayerPad_RAYBIRD_MakeSharedPtr_RAYBIRD(tag));
            if (s->wC78 != -1) {
                void* x = D_00872CE8->p6F8;
                if (x) {
                    func_00298E00(x, s->wC78, F(30.0f, 0.0f));
                    func_00298C50(x, s->wC78, 0);
                }
                s->wC78 = -1;
            }
            s->wC6C = 0;
            func_00986960(s);
            func_00447FE0(s->wAC4, 5, 0, 0.0f);
            return;
        }
        break;
    }
    func_00988050(s);
    s->f9B4 += func_001EC4E0(s->fAB8);
}
