#include "common.h"
// State update (TENTATIVE): dispatches on state byte +0x260 through a local member-pointer table
// (func_004C5A70/004C5AC0/004C5C80/004C5E60), then advances two timers with func_001F7E30().
class O {
public:
    u8 p0[0x260];
    u8 state;
    void func_004C5A70(f32 dt);
    void func_004C5AC0(f32 dt);
    void func_004C5C80(f32 dt);
    void func_004C5E60(f32 dt);
};
typedef void (O::*PM)(f32);
extern "C" f32 func_001F7E30(void);
extern "C" void func_003D80C0(void* p, f32 t);
extern "C" void func_003D8670(void* p, f32 t);
extern "C" void func_004C5940(O* s, f32 dt) {
    f32 t = func_001F7E30();
    PM tab[4] = { &O::func_004C5A70, &O::func_004C5AC0, &O::func_004C5C80, &O::func_004C5E60 };
    (s->*tab[s->state])(dt);
    func_003D80C0(s->p0 + 0x1F0, t);
    func_003D8670(s->p0 + 0x250, t);
}
