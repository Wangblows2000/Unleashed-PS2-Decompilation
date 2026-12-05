#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct E16 { f32 v; char pad[12]; };
struct It { E16* p; It(E16* q) : p(q) {} bool operator==(const It& o) const { return p == o.p; } bool operator!=(const It& o) const { return !(*this == o); } };
struct Tag { Tag() {} };
struct VecE { s32 x0; u32 n; E16* d; };
class CC_00207DD0 { public: CC_00207DD0(); virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00207DD0(); char pad[0x58]; f32 x5C; };
struct C_0084A720 { long use_count_; long weak_count_; C_0084A720() : use_count_(1), weak_count_(1) {} virtual ~C_0084A720() {} virtual void dispose(); virtual void destroy();
    void release() { if (--use_count_ == 0) { dispose(); if (--weak_count_ == 0) destroy(); } } };
struct C_0084FCE0 : C_0084A720 { CC_00207DD0* px_; C_0084FCE0(CC_00207DD0* p) : px_(p) {} virtual ~C_0084FCE0(); };
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, CC_00207DD0* p, CC_00207DD0* q);
struct SC { C_0084A720* pi_;
    SC(CC_00207DD0* p) : pi_(0) { pi_ = new C_0084FCE0(p); if (pi_ == 0) { delete p; func_000D15C0(C_0084A6B0()); } }
    SC(const SC& o) : pi_(o.pi_) { if (pi_ != 0) pi_->use_count_++; }
    ~SC() { if (pi_ != 0) pi_->release(); } };
struct SP { CC_00207DD0* px; SC pn; SP(CC_00207DD0* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); } };
extern "C" void* func_00164070();
extern "C" void func_00208F50(void*, E16*, E16*, Tag);
extern "C" void func_001832D0(void*, f32*);
extern "C" C_0084A2C0 func_000ED2F0(void*, void*);
extern "C" f32 func_001F93A0(C_0084A2C0*);
extern "C" SP func_00162200(void*, SP, f32);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_00207980(char* o, VecE* v, void* a2, f32* a3, void* t0, void* t1, f32 f) {
    void* r = func_00164070();
    if ((VecE*)(o + 0x68) != v) func_00208F50(o + 0x68, v->d, v->d + v->n, Tag());
    func_001832D0(r, a3);
    f32 len;
    {
        C_0084A2C0 d = func_000ED2F0(t0, a2);
        d.y = 0.0f;
        C_0084A2C0 e(a3[0], 0.0f, a3[2]);
        len = func_001F93A0(&d) / func_001F93A0(&e);
    }
    f32 sum = 0.0f;
    for (It i(v->d), end(v->d + v->n); i != end; i.p++) sum = sum + 0.075f * i.p->v;
    SP p(new CC_00207DD0());
    p.px->x5C = len - 0.25f - sum;
    func_00162200(o + 0xC4, p, 0.0f);
    func_000DB420(o + 0x80, a2);
    func_000DB420(o + 0x90, a3);
    func_000DB420(o + 0xA0, t0);
    func_000DB420(o + 0xB0, t1);
    *(f32*)(o + 0xC0) = f;
}
