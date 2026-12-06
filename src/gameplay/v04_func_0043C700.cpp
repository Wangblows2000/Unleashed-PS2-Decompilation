#include "common.h"
struct Q { char b[0xC]; };
extern "C" void func_00517E30(void* r, const Q* q);
class CVector { public: f32 x, y, z; CVector(const Q& q) { func_00517E30(this, &q); } virtual ~CVector() {} };
struct Obj {
    u8 active; char pad1[0xF];
    CVector pos;
    s32 timer;
    f32 period;
    Q m28;
    f32 a34;
    f32 a38;
    char pad3c[4];
    s32 cnt;
    f32 t;
};
extern "C" CVector func_001F93C0(const CVector& a);
extern "C" CVector func_0016F6D0(const CVector& a, f32 s);
extern "C" CVector func_000DB420(CVector* a, const CVector& b);
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* n);
extern "C" void func_000E1DB0(void* m, int f);
extern "C" char D_00872C34;
extern "C" void* D_00872CC0;
extern "C" char D_00874C40[];
extern "C" char D_008979D0[];
inline void* getMgr() {
    if (D_00872CC0 == 0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_008979D0);
            D_00872C34 = 1;
        }
        void* p = D_00874C40;
        D_00872CC0 = p;
    }
    return D_00872CC0;
}
extern "C" void func_0043C700(Obj* o, f32 dt) {
    if (o->active) {
        o->t += dt;
        if (o->period / 2.0f < o->t) {
            o->t = 0.0f;
            o->cnt++;
            if (o->cnt % 2 == 0) {
                if (o->timer > 0) {
                    o->timer--;
                    if (o->timer <= 0) {
                        func_000E1DB0(getMgr(), 0);
                        o->active = 0;
                    }
                }
                o->a34 -= o->a38;
                if (o->a34 < 0.0f) {
                    o->a34 = 0.0f;
                }
                func_000DB420(&o->pos, func_0016F6D0(func_001F93C0(CVector(o->m28)), o->a34));
            } else {
                func_000DB420(&o->pos, func_0016F6D0(func_0016F6D0(func_001F93C0(CVector(o->m28)), o->a34), -1.0f));
            }
        }
    }
}
