#include "common.h"
// Line-of-sight style test from pos (+1.2 up) along dir; true unless the hit object belongs to self->h118 (TENTATIVE).
extern "C" void func_001F94C0(void* v);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct T102W { int h; T102W(const T102W& o); };
struct T102Hit { C_0084A2C0 p; C_0084A2C0 n; void* obj; };
struct T102S { char pad[0x118]; int h118; char pad2[0x124 - 0x11C]; int h124; };
extern "C" char* D_00872F48;
extern "C" void* func_001ECFA0(void* p);
extern "C" T102W func_00201E80(void* p);
extern "C" C_0084A2C0 func_000ED300(void* a, const C_0084A2C0* b);
extern "C" C_0084A2C0 func_000DB420(void* d, const C_0084A2C0* s);
extern "C" int func_00201EA0(T102W* w, T102Hit* h, C_0084A2C0* from, void* to, int mask);
extern "C" void* func_00201C00(void* o);
extern "C" int func_0010BB70(void* o);
extern "C" int func_002BD770(T102S* self, void* pos, void* to) {
    T102W w = func_00201E80(func_001ECFA0(D_00872F48));
    C_0084A2C0 c0;
    C_0084A2C0 c1;
    C_0084A2C0 c2;
    func_000DB420(&c2, &func_000ED300(pos, &C_0084A2C0(0.0f, 1.2f, 0.0f)));
    int mask = self->h124;
    T102Hit h;
    if (func_00201EA0(&w, &h, &c2, to, mask)) {
        if (func_00201C00(h.obj) && self->h118 == func_0010BB70(func_00201C00(h.obj))) return 1;
        return 0;
    }
    return 1;
}
