#include "common.h"
struct V3 { f32 x, y, z; };
struct M { f32 m[16]; };
extern "C" void func_0029E110(M* out, void* src);
extern "C" void func_000D7990(V3* o, const V3* v, M* m);
extern "C" f32 func_0067B358(f32 x);
extern "C" f32 fabsf(f32);
extern "C" f32 func_0029DDC0(char* cam, f32* out, const V3* in, s32 w, s32 h) {
    M m;
    V3 p;
    func_0029E110(&m, cam + 0x100);
    func_000D7990(&p, in, &m);
    f32 t = func_0067B358(9.587378e-05f * (f32)(*(s32*)(cam + 0x9C) >> 1));
    f32 fw = (f32)w;
    f32 fh = (f32)h;
    f32 d = t * fabsf(p.z);
    f32 x, y;
    if (d > 0.01f) {
        x = p.x / d / *(f32*)(cam + 0xA0);
        y = p.y / d;
    } else {
        x = p.x / *(f32*)(cam + 0xA0);
        y = p.y;
    }
    out[0] = 0.5f * (fw * x);
    out[1] = 0.5f * (-fh * y);
    out[0] = out[0] + 0.5f * fw;
    out[1] = out[1] + 0.5f * fh;
    return p.z;
}
