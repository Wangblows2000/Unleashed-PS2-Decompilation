#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" f32 D_008700EC;
extern "C" f32 D_00871370;
extern "C" f32 D_008730F8;
extern "C" V D_007C2DD0;
extern "C" char* func_00170A40(void*);
extern "C" f32 func_0017F480(void*);
extern "C" void func_001873A0(void*, f32, f32);
extern "C" void func_001699C0(void*, V*);
extern "C" V func_001F93C0(V*);
extern "C" f32 func_00184230(void*);
extern "C" s32 func_00167510(void*, void**, f32*, s32);
extern "C" f32 func_00167660(void*);
extern "C" V func_00184270(void*);
extern "C" V func_0016F6E0(const V&, f32);
extern "C" void func_001F92F0(V*, const V&);
extern "C" void func_001834F0(void*, V*, f32);
extern "C" void func_00261160(void*);
extern "C" void func_00265930(void* s) {
    char* p = func_00170A40(s);
    func_001873A0(p, func_0017F480(p), D_008700EC * D_00871370);
    V v;
    func_001699C0(s, &v);
    V n = func_001F93C0(&v);
    V w(D_007C2DD0);
    f32 a = func_00184230(p);
    void* h;
    f32 m;
    f32 k;
    if (func_00167510(*(void**)(p + 0x114), &h, &m, 0x9F)) {
        k = m * func_00167660(h);
    } else {
        k = D_008730F8;
    }
    if (!(k * func_0017F480(p) <= a)) {
        k = -a / func_0017F480(p);
    }
    func_001F92F0(&w, func_0016F6E0(func_00184270(p), k));
    func_001834F0(p, &w, func_0017F480(p));
    func_00261160(s);
}
