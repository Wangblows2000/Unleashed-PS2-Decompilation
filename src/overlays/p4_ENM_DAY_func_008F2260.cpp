#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct Hit8F2260 {
    u8 hit;
    u8 pad[0xF];
    CVector_ENM_DAY n;
    CVector_ENM_DAY p;
    u8 tail[0x10];
    Hit8F2260() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct S8F2260 {
    u8 pad0[0xA80];
    void* pA80;
    u8 padA84[0xB00 - 0xA84];
    CVector_ENM_DAY vB00;
};
extern "C" f32 D_008709B4;
extern "C" CVector_ENM_DAY func_008CF2B0(const CVector_ENM_DAY& a);
extern "C" void func_00211A00(void* o, Hit8F2260* h, const CVector_ENM_DAY& d, s32 n, f32 k);
extern "C" bool func_008F2260(S8F2260* s) {
    if (s->pA80 == 0) return false;
    CVector_ENM_DAY v = func_008CF2B0(s->vB00);
    v.y = 0.0f;
    Hit8F2260 hit;
    func_00211A00(s->pA80, &hit, func_008CF2B0(v), 1, D_008709B4);
    return hit.hit == 1;
}
