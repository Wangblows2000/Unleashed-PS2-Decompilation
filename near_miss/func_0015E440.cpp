// near miss: 26/57, frame 0x50 vs 0x60; stack copies use ld vs lwc1
#include "common.h"
struct UnkAny {
    u8 unk0;
};
extern "C" s32 func_0015E530(...);
extern "C" UnkAny* func_0015FA50(UnkAny* self);
extern "C" void func_0015E170(void);
extern "C" void func_0015E220(void);
inline void* operator new(unsigned int, void* p) { return p; }
struct V2 {
    f32 x, y;
};
struct V3 {
    V2 xy;
    f32 z;
};
struct F {
    V3 v;
    s32 d;
    F(const F& o) : v(o.v), d(o.d) {}
};
struct VT {
    void (*mgr)(void);
    void (*inv)(void);
};
extern "C" s8 D_00872DF8;
extern "C" VT D_00872E00;
static inline void assign_functor(F f, F* dst) {
    new (dst) F(f);
}
static inline bool vt_assign_to(F f, F* dst) {
    if (!func_0015E530(func_0015FA50((UnkAny*)&f))) {
        assign_functor(f, dst);
        return true;
    }
    return false;
}
struct Fn {
    VT* vt;
    F functor;
    void assign_to(F f) {
        if (!D_00872DF8) {
            D_00872E00.mgr = func_0015E170;
            D_00872E00.inv = func_0015E220;
            D_00872DF8 = 1;
        }
        if (vt_assign_to(f, &functor)) {
            vt = &D_00872E00;
        } else {
            vt = 0;
        }
    }
};
extern "C" void func_0015E440(Fn* self, const F& g) {
    self->assign_to(g);
}
