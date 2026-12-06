#include "common.h"
struct V3 { u8 raw[0xC]; };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH();
    CVector_ENM_NIGH(const V3* in);
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F94C0(CVector_ENM_NIGH* v);
extern "C" void func_00517E30(CVector_ENM_NIGH* out, const V3* in);
inline CVector_ENM_NIGH::CVector_ENM_NIGH() { func_001F94C0(this); }
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const V3* in) { func_00517E30(this, in); }
struct Prm { u8 pad[0x10]; f32 f10; u8 pad14[0x20 - 0x14]; f32 f20; u8 pad24[0x64 - 0x24]; f32 f64; u8 pad68[0x80 - 0x68]; f32 f80; u8 pad84[0x90 - 0x84]; f32 f90; };
struct GObj { u8 pad[0x40]; Prm* p40; };
struct S {
    u8 pad0[0x520];
    u8 m520[0x99C - 0x520];
    V3 v99C;
    u8 pad9A8[0x9E8 - 0x9A8];
    s32 f9E8;
    u8 pad9EC[0xA3C - 0x9EC];
    s32 fA3C;
    u8 padA40[0xCC0 - 0xA40];
    f32 fCC0;
    f32 fCC4;
    f32 fCC8;
    u8 padCCC[0xCE0 - 0xCCC];
    f32 fCE0;
    f32 fCE4;
    f32 fCE8;
    u8 padCEC[0x1050 - 0xCEC];
    s32 f1050;
    s32 f1054;
    u8 pad1058[0x1060 - 0x1058];
    u8 m1060[0x10];
};
struct Ctx { u8 pad[8]; s32 f8; s32 fC; };
extern "C" GObj* D_008732BC;
extern "C" CVector_ENM_NIGH func_008D2A00(const void* a, const void* b);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
extern "C" f32 func_001F93B0(CVector_ENM_NIGH* v);
extern "C" s32 func_008D2A30(S* s, CVector_ENM_NIGH* v);
extern "C" s32 func_008D2D30(S* s, s32 a, s32 b, s32 c);
extern "C" void func_008D2DD0(S* s);
extern "C" Prm* func_002ED320();
extern "C" s32 func_002F9570();
extern "C" void func_008D4330(S* s, s32 a, s32 b, f32 k);
extern "C" void func_008D4910(S* s, s32 a);
extern "C" void CStateRunaway_vfunc01_ENM_NIGH(Ctx* c, S* s) {
    CVector_ENM_NIGH v;
    if (c->f8 == 0) {
        func_008D0250(&v, func_008D2A00(s->m1060, s->m520));
        if (func_001F93B0(&v) < 0.03999999538064003f) c->f8 = 1;
    } else {
        func_008D0250(&v, func_008D2A00(&CVector_ENM_NIGH(&s->v99C), s->m520));
        s->f1054 = 1;
    }
    s32 r = func_008D2A30(s, &v);
    s32 n;
    if (s->f9E8 != 1) n = (s32)D_008732BC->p40->f20;
    else n = (s32)D_008732BC->p40->f90;
    s->fA3C += func_008D2D30(s, s->fA3C, r, n);
    func_008D2DD0(s);
    f32 f;
    if (s->f9E8 != 1) f = func_002ED320()->f10;
    else f = func_002ED320()->f80;
    s->fCC0 = s->fCE0 * f;
    s->fCC8 = s->fCE8 * f;
    if (c->fC) {
        if (func_002F9570() == 0) func_008D4330(s, 0xE, 6, D_008732BC->p40->f64);
    } else if (s->f1050) {
        func_008D4910(s, 1);
    }
}
