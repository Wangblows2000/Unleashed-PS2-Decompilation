#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
struct V4 {
    f32 x, y, z, w;
    V4(const V4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    V4& operator=(const V4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};
extern "C" V4 D_007C2DC0;
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M() {} void operator=(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
extern "C" V4 func_001F8AC0(const CVector_PHOENIX& v, s32 ang);
extern "C" s32 func_009875B0(void* s, s32 id, M* out);
extern "C" void func_001F9E80(M* m, const V4* q);
extern "C" void func_0023B040(void* s, s32 a, M* m);
struct E { u32 u0; s32 u4; u8 pad[0x124 - 8]; s32 u124; };
extern "C" E D_0099D230[];
struct T16O6B10 { u8 p0[0xA94]; s32 ua94[7]; };
extern "C" void func_00986B10(T16O6B10* s) {
    M m;
    V4 v = D_007C2DC0;
    for (u32 i = 0; i < 7; i++) {
        m = D_007C2DE0;
        v = D_007C2DC0;
        E* e = &D_0099D230[i];
        if (e->u124) {
            switch (e->u0) {
            case 0:
            case 1:
            case 2:
                v = func_001F8AC0(CVector_PHOENIX(1.0f, 0.0f, 0.0f), 0x3FFF);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                v = func_001F8AC0(CVector_PHOENIX(0.0f, 0.0f, -1.0f), 0x3FFF);
                break;
            }
            func_009875B0(s, e->u4, &m);
            func_001F9E80(&m, &v);
            func_0023B040(s, s->ua94[e->u0], &m);
        }
    }
}
