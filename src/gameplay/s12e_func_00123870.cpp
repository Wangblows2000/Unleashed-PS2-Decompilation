#include "common.h"
struct O;
typedef void (O::*PM)();
struct St { s32 a; u8 k, c, b, z; };
struct P { void func_00138220(const St&); };
extern "C" s32 func_0013C050(void*);
extern "C" s32 func_00137050(P*);
extern "C" s32 func_00136F20(P*, s32);
extern "C" void func_001234F0(O*, s32, PM, s32);
struct O {
    s32 state;
    P* p4;
    char pad8[8];
    char sub[4];
    void func_00123E90();
    void func_00123C70();
    void func_00123870();
};
static inline void step(O* s, const PM& pm, u8 k, u8 z) {
    s->state = func_0013C050(s->sub);
    (s->*pm)();
    s32 a = func_00137050(s->p4);
    s32 b = func_00137050(s->p4);
    s32 c = func_00136F20(s->p4, -1);
    P* p = s->p4;
    St st;
    st.k = k; st.c = c; st.a = a; st.b = b; st.z = z;
    p->func_00138220(st);
}
void O::func_00123870() {
    func_00123E90();
    for (;;) {
        switch (state) {
        case 0x132: func_001234F0(this, 0x12, &O::func_00123E90, 6); continue;
        case 0x128: func_001234F0(this, 0x12, &O::func_00123E90, 4); continue;
        case 0x129: func_001234F0(this, 0x12, &O::func_00123E90, 5); continue;
        }
        break;
    }
    for (;;) {
        switch (state) {
        case 0x108: { PM pm = &O::func_00123C70; step(this, pm, 0xF, 0); } continue;
        case 0x3E: { PM pm = &O::func_00123C70; step(this, pm, 0x28, 0); } continue;
        case 0x3C: { PM pm = &O::func_00123C70; step(this, pm, 0x28, 3); } continue;
        case 0x10B: { PM pm = &O::func_00123C70; step(this, pm, 0x28, 2); } continue;
        case 0x10A: { PM pm = &O::func_00123C70; step(this, pm, 0x28, 4); } continue;
        case 0x109: { PM pm = &O::func_00123C70; step(this, pm, 0x10, 0); } continue;
        }
        break;
    }
}
