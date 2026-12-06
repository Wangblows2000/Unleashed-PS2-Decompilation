#include "common.h"
struct UnkAny {
    u8 unk0;
};
extern "C" s32 func_0015E530(...);
extern "C" UnkAny* func_001CEED0(UnkAny* self);
extern "C" void func_001C0240(void);
extern "C" void func_001C02F0(void);
inline void* operator new(unsigned int, void* p) { return p; }
struct V3 {
    f32 v[3];
};
struct F {
    V3 v;
    s32 d;
};
struct G {
    V3 v;
    s32 d;
    G(const V3& a, s32 b) : v(a), d(b) {}
};
struct VT {
    void (*mgr)(void);
    void (*inv)(void);
};
extern "C" VT D_00872F10;
extern "C" s8 D_00872F08;
struct Fn {
    VT* vt;
    F functor;
};
static inline void assign_functor(F f, F* dst) {
    new (dst) G(f.v, f.d);
}
struct Tag {};
static inline bool assign_to(F f, F* dst, Tag) {
    if (!func_0015E530(func_001CEED0((UnkAny*)&f))) {
        assign_functor(f, dst);
        return true;
    }
    return false;
}
extern "C" void func_001C0750(Fn* self, const F& g) {
    F f = g;
    if (!D_00872F08) {
        D_00872F10.inv = func_001C02F0;
        D_00872F10.mgr = func_001C0240;
        D_00872F08 = 1;
    }
    if (assign_to(f, &self->functor, Tag())) {
        self->vt = &D_00872F10;
    } else {
        self->vt = 0;
    }
}
