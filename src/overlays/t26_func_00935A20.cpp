/* t26: ENM_NIGH 0x00935A20, 428 bytes. Stretch/rope step: re-anchor at the matrix origin, grow the length by the velocity, place the tip along the matrix axis, damp the velocity, update the stretch scale (clamped to 1.5) and mark the state finished once the tip reaches the rest length; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct M64 { f32 m[16]; };
struct S935A20 {
    u8 state; u8 pad1[7];
    f32 len;
    f32 cur;
    V base;
    V tip;
    V vel;
    f32 f40;
    f32 scale;
    u8 pad48[8];
    M64 mtx;
};
extern "C" V func_001F9D00(const M64* m);
extern "C" V func_001F9C80(const M64* m);
extern "C" V func_008D0250(void* a, const V& b);
extern "C" f32 func_001F93A0(const V* v);
extern "C" V func_008D29B0(const V* a, f32 s);
extern "C" V func_008D1D10(const V& a, const V& b);
extern "C" V func_001F93C0(const V* v);
extern "C" void func_001F92E0(V* d, const V* s);
extern "C" V func_008D2A00(void* a, const V& b);
extern "C" void func_00935A20(S935A20* s, f32 dt) {
    func_008D0250(&s->base, func_001F9D00(&s->mtx));
    s->cur += func_001F93A0(&s->vel);
    func_008D0250(&s->tip, func_008D1D10(s->base, func_008D29B0(&func_001F9C80(&s->mtx), s->cur)));
    func_001F92E0(&s->vel, &func_008D29B0(&func_008D29B0(&func_008D29B0(&func_001F93C0(&s->vel), s->len), 0.005f), dt));
    f32 sc = 1.0f + 0.5f * (s->cur / s->len);
    s->scale = sc;
    if (!(sc < 1.5f)) s->scale = 1.5f;
    bool done = func_001F93A0(&func_008D2A00(&s->tip, s->base)) >= s->len;
    if (done) s->state = 2;
}
