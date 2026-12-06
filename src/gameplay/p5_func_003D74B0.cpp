/*
 * func_003D74B0 -- SLUS_218.46, 0x003D74B0, 256 bytes. Names are placeholders.
 * Counts down the timer at self+0x1AC; when it has run out, tests a vector against the matrix at self+0xC0
 * and on success restarts the timer (0.25) and calls GimSonicDashPanel_SendApplyImpulse and func_003D7880.
 */
#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct M_003D74B0;
extern "C" void func_001FA490(M_003D74B0* d, const void* s);
struct M_003D74B0 {
    char b[0x40];
    M_003D74B0() {}
    M_003D74B0& operator=(const M_003D74B0& s) { func_001FA490(this, &s); return *this; }
};
struct S_003D74B0 {
    char pad0[0xC0];
    char mtx[0xDC];
    void* x19C;
    char pad1A0[0xC];
    f32 timer;
};
extern "C" C_0084A2C0 func_003D68F0(void*);
extern "C" C_0084A2C0 func_003D6840(void*);
extern "C" void func_001FA0B0(M_003D74B0*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" s32 func_001F8300(C_0084A2C0*, M_003D74B0*);
extern "C" void GimSonicDashPanel_SendApplyImpulse(S_003D74B0*);
extern "C" void func_003D7880(S_003D74B0*);
extern "C" void func_003D74B0(S_003D74B0* self, f32 dt) {
    M_003D74B0 m;
    C_0084A2C0 v;
    if (self->timer > 0.0f) {
        self->timer = self->timer - dt;
        return;
    }
    m = *(M_003D74B0*)self->mtx;
    func_001FA0B0(&m, func_003D68F0(self->x19C));
    func_000DB420(&v, func_003D6840(self->x19C));
    if (func_001F8300(&v, &m)) {
        self->timer = 0.25f;
        GimSonicDashPanel_SendApplyImpulse(self);
        func_003D7880(self);
    }
}
