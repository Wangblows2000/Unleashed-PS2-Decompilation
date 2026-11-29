#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct M { f32 m[16]; };
extern "C" f32 D_00873870;
extern "C" char* func_00170A40(void* s);
extern "C" void func_001699C0(void* s, V* v);
extern "C" V func_0016DE60(char* p);
extern "C" V func_000DB420(V* d, const V& s);
extern "C" void func_001F94D0(V* v, f32 s);
extern "C" void func_001FA490(M* d, const void* s);
extern "C" void func_001F9E60(M* m);
extern "C" void func_001F92F0(V* d, V* s);
extern "C" void func_001F94E0(V* d, void* m);
extern "C" int func_00167510(void* t, int* h, f32* v, int id);
extern "C" f32 func_00167660(int h);
extern "C" f32 func_001640A0(void* s);
extern "C" void func_001832D0(char* p, V* v);
static inline f32 param(void* t, int id) {
    int h;
    f32 v;
    if (func_00167510(t, &h, &v, id)) return v * func_00167660(h);
    return D_00873870;
}
static inline void lim(f32& vel, f32 pos, f32 max, void* self) {
    f32 n = pos + vel * func_001640A0(self);
    if (n > max) {
        vel = max - pos;
        vel /= func_001640A0(self);
    } else if (n < -max) {
        vel = -max - pos;
        vel /= func_001640A0(self);
    }
}
extern "C" void func_00496E90(void* self) {
    char* pl = func_00170A40(self);
    V v;
    func_001699C0(self, &v);
    V p;
    func_000DB420(&p, func_0016DE60(pl));
    V w(v.x, v.y, 0.0f);
    func_001F94D0(&w, *(f32*)(pl + 0x1344));
    {
        M m;
        func_001FA490(&m, pl + 0x1370);
        func_001F9E60(&m);
        V t(*(V*)(pl + 0x1330));
        func_001F92F0(&p, &t);
        func_001F94E0(&p, &m);
        f32 lx = param(*(void**)(pl + 0x14D8), 0x14B);
        f32 ly = param(*(void**)(pl + 0x14D8), 0x14A);
        lim(w.x, p.x, lx, self);
        lim(w.y, 0.7f + p.y, ly, self);
    }
    w.z = -*(f32*)(pl + 0x1340);
    func_001F94E0(&w, pl + 0x1370);
    func_001832D0(pl, &w);
}
