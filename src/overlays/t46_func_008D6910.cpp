#include "common.h"
struct CVector_ENM_DAY {
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M { f32 m[16]; };
struct Q { f32 x, y, z, w; Q() {} Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
struct S {
    u8 p0[0x4D0]; M u4D0;
    u8 p1[0x530 - 0x510]; Q u530;
    u8 p2[0xA2C - 0x540]; H* uA2C;
    u8 p3[0xA50 - 0xA30]; u8 uA50[0x10]; u8 uA60[0x10];
};
extern "C" void* D_00872CE8;
extern "C" void* D_00872F58;
extern "C" void* D_00872FCC;
extern "C" void* D_00873000;
extern "C" u32 D_0093CCC8[];
extern "C" void func_001F7BD0(S* s, s32 a, s32 b);
extern "C" CVector_ENM_DAY func_001F9D00(void* m);
struct R { u8 p[0x50]; volatile s32 u50; };
extern "C" R* func_001F8060(S* s);
extern "C" void* func_000F01E0(void* a, s32 b);
extern "C" void func_005182E0(M* out, void* a);
extern "C" void func_001F8A30(M* out, void* a);
extern "C" M func_001FA500(const M& a, const M& b);
extern "C" void func_001FA490(M* d, const M& s);
extern "C" Q func_001F8B90(const M& m);
extern "C" void func_001F9E80(M* m, Q q);
extern "C" CVector_ENM_DAY func_001F9C80(void* m);
extern "C" CVector_ENM_DAY func_008CF260(void* a, const CVector_ENM_DAY& b);
extern "C" void func_008D53D0(S* s);
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" H* hkpCapsuleShape_Construct(H* p, V4* a, V4* b, f32 r);
extern "C" void func_0023AD20(S* s);
extern "C" s32 func_0023AD70(S* s, CO_008D2510_008D3660* c, H* h, void* f, void* m);
extern "C" void func_0023B0A0(S* s, s32 a);
extern "C" void func_008D5100(S* s);
extern "C" void func_008D7580(S* s);
inline H* Cap(H* h) {
    V4 q(0.0f, 0.0f, 0.7f, 0.0f);
    V4 p(0.0f, 0.0f, 0.0f, 0.0f);
    return hkpCapsuleShape_Construct(h, &p, &q, 0.5f);
}
inline void* Lookup(void* g, u8* x) { return func_000F01E0(g, *(s32*)(x + 0x50)); }
extern "C" void func_008D6910(S* s) {
    func_001F7BD0(s, 2, 0x010003E8);
    func_001F9D00(&s->u4D0);
    M a;
    func_005182E0(&a, func_000F01E0(D_00872CE8, func_001F8060(s)->u50));
    M b;
    func_001F8A30(&b, &s->u530);
    func_001FA490(&b, func_001FA500(a, b));
    s->u530 = func_001F8B90(b);
    func_001F9E80(&s->u4D0, s->u530);
    func_008CF260(s->uA60, func_008CF260(s->uA50, func_001F9C80(&s->u4D0)));
    func_008D53D0(s);
    H* h = func_00552A30(D_00872F58, 0x40, 0x26);
    h->sz = 0x40;
    if (h) h = Cap(h);
    s->uA2C = h;
    func_0023AD20(s);
    u32 id = D_0093CCC8[0];
    {
        CO_008D2510_008D3660 co(id);
        func_0023AD70(s, &co, s->uA2C, D_00872FCC, &s->u4D0);
    }
    {
        CO_008D2510_008D3660 co(id);
        func_0023AD70(s, &co, s->uA2C, D_00873000, &s->u4D0);
    }
    func_0023B0A0(s, 1);
    func_008D5100(s);
    func_008D7580(s);
}
