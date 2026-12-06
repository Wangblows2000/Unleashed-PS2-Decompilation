#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_GAIA_2ND() {}
};
struct M { char b[0x40]; };
struct CMessage_GAIA_2ND {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct C_0086EF58 : CMessage_GAIA_2ND {
    CVector_GAIA_2ND* p;
    C_0086EF58(CVector_GAIA_2ND* v) : p(v) {}
    virtual ~C_0086EF58() {}
};
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class UnkVirt_00987F40 {
public:
    char pad[0x1C];
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10) V4(11) V4(12) V4(13) V4(14)
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(CMessage_GAIA_2ND* q);
};
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CO_00992360_00994490 {
    char pad[0xC];
    CO_00992360_00994490(const char* s);
    ~CO_00992360_00994490();
};
struct T { u8 p0[0x520]; CVector_GAIA_2ND unk520; u8 p1[0xAD8 - 0x530]; u8 uAD8[0x59E0 - 0xAD8]; f32 unk59E0; u8 p2[0x5A18 - 0x59E4]; s32 u5A18; };
extern "C" void* D_00872F48;
extern "C" void* D_00872B6C;
extern "C" char D_007C2DE0[];
extern "C" char D_0099D900[];
extern "C" char D_0099D908[];
extern "C" char D_0099D938[];
extern "C" void* func_00164120(void*);
extern "C" s32 func_009941A0(void*, const void*);
extern "C" void* func_0016B850(void*);
extern "C" UnkVirt_00987F40* func_001ED790(void*, s32, s32);
extern "C" void func_001F92F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F9F50(M*, s32);
extern "C" void func_001F94E0(CVector_GAIA_2ND*, const M&);
extern "C" f32 func_001F9300(const CVector_GAIA_2ND&, const CVector_GAIA_2ND&);
extern "C" bool func_00986240(T*);
extern "C" SP func_001620C0(void*, const CO_00992360_00994490&, f32);
extern "C" void func_00987F40(T* s) {
    void* r = func_00164120(s->uAD8);
    if (func_009941A0(r, D_0099D900) && func_009941A0(r, D_0099D908) && func_009941A0(r, D_0099D938)) {
        if (!func_009941A0(func_0016B850(func_001ED790(D_00872F48, 0, 0)), D_00872B6C)) {
            CVector_GAIA_2ND p;
            C_0086EF58 q(&p);
            func_001ED790(D_00872F48, 0, 0)->v63(&q);
            func_001F92F0(&p, s->unk520);
            M m;
            func_001FA490(&m, D_007C2DE0);
            func_001F9F50(&m, (s32)(182.04443359375f * s->unk59E0));
            CVector_GAIA_2ND w(0.0f, 0.0f, 1.0f);
            func_001F94E0(&w, m);
            if (func_001F9300(w, p) < 0.0f) {
                if (func_00986240(s)) s->u5A18 = 5;
                else s->u5A18 = 3;
                CO_00992360_00994490 c(D_0099D908);
                func_001620C0(s->uAD8, c, 0.0f);
            }
        }
    }
}
