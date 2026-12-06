#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
extern "C" CVector_ENM_DAY func_008D0AE0(void* a, void* b);
extern "C" f32 func_001F93A0(CVector_ENM_DAY* v);
struct E8DDEC0 {
    u8 u0;
    u8 p1[0xF];
    u8 u10[0x10];
    u8 u20[0x30];
    u8 on(u8 st) { return st != 0; }
    f32 dist(u8 st) {
        if (st == 0) return 0.0f;
        CVector_ENM_DAY t = func_008D0AE0(u20, u10);
        return func_001F93A0(&t);
    }
};
struct S8DDEC0 {
    u8 p0[0x204];
    f32 u204;
    u8 p208[0x220 - 0x208];
    E8DDEC0 e[0x30];
};
extern "C" void func_008DDEC0(S8DDEC0* s) {
    for (s32 i = 0; i < 0x30; i++) {
        u8 st = s->e[i].u0;
        if (s->e[i].on(st)) {
            if (s->e[i].dist(st) > s->u204) {
                s->e[i].u0 = 2;
            }
        }
    }
}
