#include "common.h"
extern "C" void func_001F94C0(void* d);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX() { func_001F94C0(this); }
    virtual ~CVector_PHOENIX() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
extern "C" CVector_PHOENIX func_00984D00(const CVector_PHOENIX& a, s32 b);
extern "C" CVector_PHOENIX func_00984D10(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" void func_00278C80(void* s, CVector_PHOENIX* v, CVector_PHOENIX* w, f32 a, f32 b, f32 c);
extern "C" void func_001F9E80(M* m, const void* q);
extern "C" CVector_PHOENIX func_001F9C80(const M& m);
struct T16O7130 {
    u8 pad[0x520]; CVector_PHOENIX u520; u8 u530[0xB50 - 0x530]; CVector_PHOENIX ub50;
    u8 pad2[0xCC0 - 0xB60]; CVector_PHOENIX ucc0;
};
extern "C" void func_00987130(T16O7130* s, s32 k, f32 a, f32 b, f32 c) {
    CVector_PHOENIX v;
    func_00984190(v, func_00984D10(func_00984D00(s->ub50, k), s->u520));
    v.y = 0.0f;
    func_00278C80(s, &v, &s->ucc0, a, b, c);
    M m(D_007C2DE0);
    func_001F9E80(&m, s->u530);
    func_00984190(s->ucc0, func_001F9C80(m));
}
