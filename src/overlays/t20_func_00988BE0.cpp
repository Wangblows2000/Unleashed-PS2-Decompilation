#include "common.h"
struct M { char b[0x40]; };
struct V3 { f32 x, y, z; };
struct V2 { f32 x, y; };
struct Cam { char pad[0x9C]; s32 fov; f32 aspect; };
class UnkVirt_00988BE0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Cam* v10();
};
struct T { u8 p0[0x9A0]; u8 u9A0[0x40]; };
extern "C" UnkVirt_00988BE0* D_00872CAC;
extern "C" void func_001FA490(M*, const void*);
extern "C" M func_0029E110(const M&);
extern "C" V3 func_000D7990(const V3*, const M&);
extern "C" f32 func_0067B358(f32);
extern "C" f32 fabsf(f32);
extern "C" f32 func_00988BE0(T* s, V2* out, const V3* p, s32 w, s32 h) {
    Cam* c = D_00872CAC->v10();
    s32 fov = c->fov;
    f32 aspect = c->aspect;
    M m;
    func_001FA490(&m, s->u9A0);
    const V3& v = func_000D7990(p, func_0029E110(m));
    f32 t = func_0067B358(9.587378008291125e-05f * (f32)(fov >> 1));
    f32 fw = w;
    f32 fh = h;
    f32 d = t * fabsf(v.z);
    f32 x, y;
    if (d > 0.01f) {
        x = v.x / d / aspect;
        y = v.y / d;
    } else {
        x = v.x / aspect;
        y = v.y;
    }
    out->x = 0.5f * (fw * x);
    out->y = 0.5f * (-fh * y);
    out->x = out->x + 0.5f * fw;
    out->y = out->y + 0.5f * fh;
    return v.z;
}
