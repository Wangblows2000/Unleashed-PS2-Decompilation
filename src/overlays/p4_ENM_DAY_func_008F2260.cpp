#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_008621F8() {}
};
struct Hit8F2260 {
    u8 hit;
    u8 pad[0xF];
    C_008621F8 n;
    C_008621F8 p;
    u8 tail[0x10];
    Hit8F2260() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct S8F2260 {
    u8 pad0[0xA80];
    void* pA80;
    u8 padA84[0xB00 - 0xA84];
    C_008621F8 vB00;
};
extern "C" f32 D_008709B4;
extern "C" C_008621F8 func_008CF2B0(const C_008621F8& a);
extern "C" void func_00211A00(void* o, Hit8F2260* h, const C_008621F8& d, s32 n, f32 k);
extern "C" bool func_008F2260(S8F2260* s) {
    if (s->pA80 == 0) return false;
    C_008621F8 v = func_008CF2B0(s->vB00);
    v.y = 0.0f;
    Hit8F2260 hit;
    func_00211A00(s->pA80, &hit, func_008CF2B0(v), 1, D_008709B4);
    return hit.hit == 1;
}
