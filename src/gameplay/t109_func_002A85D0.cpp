#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct P2A { char pad[0x114]; void* m114; };
extern "C" f32 D_00873228;
extern "C" P2A* func_00164070(void* s);
extern "C" int func_00167510(void* t, void** a, f32* b, int id);
extern "C" f32 func_00167660(void* a);
extern "C" f32 func_00184230(P2A* p);
extern "C" V func_0016E680(P2A* p);
extern "C" V func_000DB420(V* self, const V& o);
extern "C" V func_0016E060(P2A* p);
extern "C" V func_00184270(P2A* p);
extern "C" V func_0016F6E0(const V* v, f32 f);
extern "C" V func_0016F6D0(const V* v, f32 f);
extern "C" int func_001856C0(P2A* p, int i);
extern "C" void Vec3_Normalize(V* v);
extern "C" f32 func_001646F0(void* s);
extern "C" void func_0016E840(P2A* p, const V* v);
extern "C" void func_002A85D0(void* s) {
    void* pa;
    f32 qa;
    P2A* p = func_00164070(s);
    V dir;
    f32 lim;
    if (func_00167510(p->m114, &pa, &qa, 0x10C)) lim = qa * func_00167660(pa); else lim = D_00873228;
    if (func_00184230(p) < lim) {
        func_000DB420(&dir, func_0016E680(p));
    } else {
        V v = func_0016E060(p);
        dir.x = -v.x;
        dir.y = 0.0f;
        dir.z = v.y;
        f32 ax = (v.x < 0.0f) ? -v.x : v.x;
        if (0.16f < ax) {
            func_000DB420(&dir, func_0016F6E0(&func_00184270(p), -v.x));
        } else {
            func_000DB420(&dir, func_0016F6E0(&func_00184270(p), 0.16f));
        }
        if (func_001856C0(p, 0x14)) Vec3_Normalize(&dir);
    }
    func_0016E840(p, &func_0016F6D0(&dir, func_001646F0(s)));
}
