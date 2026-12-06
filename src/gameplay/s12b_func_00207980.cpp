#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct E16 { f32 v; char pad[12]; };
struct It { E16* p; It(E16* q) : p(q) {} bool operator==(const It& o) const { return p == o.p; } bool operator!=(const It& o) const { return !(*this == o); } };
struct Tag { Tag() {} };
struct VecE { s32 x0; u32 n; E16* d; };
class CC_00207DD0 { public: CC_00207DD0(); virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00207DD0(); char pad[0x58]; f32 x5C; };
struct boost_detail_sp_counted_base { long use_count_; long weak_count_; boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {} virtual ~boost_detail_sp_counted_base() {} virtual void dispose(); virtual void destroy();
    void release() { if (--use_count_ == 0) { dispose(); if (--weak_count_ == 0) destroy(); } } };
struct boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateBegin : boost_detail_sp_counted_base { CC_00207DD0* px_; boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateBegin(CC_00207DD0* p) : px_(p) {} virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateBegin(); };
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, CC_00207DD0* p, CC_00207DD0* q);
struct SC { boost_detail_sp_counted_base* pi_;
    SC(CC_00207DD0* p) : pi_(0) { pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateBegin(p); if (pi_ == 0) { delete p; func_000D15C0(std_bad_alloc()); } }
    SC(const SC& o) : pi_(o.pi_) { if (pi_ != 0) pi_->use_count_++; }
    ~SC() { if (pi_ != 0) pi_->release(); } };
struct SP { CC_00207DD0* px; SC pn; SP(CC_00207DD0* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); } };
extern "C" void* func_00164070();
extern "C" void func_00208F50(void*, E16*, E16*, Tag);
extern "C" void func_001832D0(void*, f32*);
extern "C" CVector func_000ED2F0(void*, void*);
extern "C" f32 func_001F93A0(CVector*);
extern "C" SP func_00162200(void*, SP, f32);
extern "C" CVector func_000DB420(void*, void*);
extern "C" void func_00207980(char* o, VecE* v, void* a2, f32* a3, void* t0, void* t1, f32 f) {
    void* r = func_00164070();
    if ((VecE*)(o + 0x68) != v) func_00208F50(o + 0x68, v->d, v->d + v->n, Tag());
    func_001832D0(r, a3);
    f32 len;
    {
        CVector d = func_000ED2F0(t0, a2);
        d.y = 0.0f;
        CVector e(a3[0], 0.0f, a3[2]);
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
