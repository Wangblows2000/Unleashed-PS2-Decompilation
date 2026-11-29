#include "common.h"
struct O { char pad[0x70]; u8 flag; char p2[3]; f32 t; };
extern "C" void* func_00164070();
extern "C" f32 func_0017F480(void* a);
extern "C" void func_001E3FE0(void* a);
extern "C" void func_0016E2C0(void* a, int n);
extern "C" void func_00176D90(void* a);
extern "C" void func_00393DE0(O* self) {
    void* s0 = func_00164070();
    if (self->flag) {
        if (!(self->t < 0.0f)) {
            f32 d = self->t - func_0017F480(s0);
            self->t = d;
            if (d <= 0.0f) {
                self->flag = 0;
                self->t = -1.0f;
                func_001E3FE0(s0);
                func_0016E2C0(s0, 0xCC);
            }
        }
    }
    func_00176D90(self);
}
