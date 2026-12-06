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
class UnkVirt_00986240 {
public:
    char pad[0x1C];
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10) V4(11) V4(12) V4(13) V4(14)
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(CMessage_GAIA_2ND* q);
};
struct T { u8 p0[0x520]; CVector_GAIA_2ND unk520; u8 p1[0x59E0 - 0x530]; f32 unk59E0; };
extern "C" void* D_00872F48;
extern "C" char D_007C2DE0[];
extern "C" UnkVirt_00986240* func_001ED790(void*, s32, s32);
extern "C" void func_001F92F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F9F50(M*, s32);
extern "C" void func_001F94E0(CVector_GAIA_2ND*, const M&);
extern "C" f32 func_001F9300(const CVector_GAIA_2ND&, const CVector_GAIA_2ND&);
extern "C" bool func_00986240(T* s) {
    CVector_GAIA_2ND p;
    C_0086EF58 q(&p);
    func_001ED790(D_00872F48, 0, 0)->v63(&q);
    func_001F92F0(&p, s->unk520);
    M m;
    func_001FA490(&m, D_007C2DE0);
    func_001F9F50(&m, (s32)(182.04443359375f * s->unk59E0));
    CVector_GAIA_2ND w(1.0f, 0.0f, 0.0f);
    func_001F94E0(&w, m);
    bool r = false;
    if (func_001F9300(w, p) < 0.0f) r = true;
    return r;
}
