#include "common.h"
class CVector_DRAGOON {
public:
    f32 x, y, z;
    CVector_DRAGOON(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_DRAGOON() {}
};
struct V4 {
    f32 x, y, z, w;
    V4(const V4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    V4& operator=(const V4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};
extern "C" V4 D_007C2DC0;
extern "C" V4 func_001F8AC0(const CVector_DRAGOON& v, s32 ang);
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_009859D0(void* s, void* p, void* m);
extern "C" void func_001F9E80(void* m, const V4* q);
struct P { s32 u0; u8 pad[0x3C]; f32 x40, y44, z48; s32 u4C; };
extern "C" void func_00985630(u8* s, P* p, void* m) {
    V4 v = D_007C2DC0;
    switch (p->u0) {
    case 1:
        v = func_001F8AC0(CVector_DRAGOON(p->x40, p->y44, p->z48), p->u4C);
        func_001FA490(m, s + 0xE80);
        break;
    default:
        v = func_001F8AC0(CVector_DRAGOON(p->x40, p->y44, p->z48), p->u4C);
        func_009859D0(s, (u8*)p + 4, m);
        break;
    }
    func_001F9E80(m, &v);
}
