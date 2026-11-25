/*
 * func_00928100 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x00928100, 100 bytes (enemy overlay, gameplay).
 * Per-frame update: while the timer at +0x9D4 is positive, subtracts the main-executable frame step
 * func_001EC4E0() (float return, no arguments) from it; then calls func_0090E200(this, dt) and
 * func_00417580(this). `x > 0.0f` compiles to c.le.s + bc1t; dt survives the call in $f20.
 * Register-proven: this $a0, dt $f12, func_001EC4E0 float return. That func_001EC4E0 is a frame time step
 * and all names are TENTATIVE.
 */
#include "common.h"
struct UnkEnm928100 {
    u8 unk0[0x9D4];
    f32 unk9D4;
};
extern "C" f32 func_001EC4E0(void);
extern "C" void func_0090E200(UnkEnm928100* self, f32 dt);
extern "C" void func_00417580(UnkEnm928100* self);
extern "C" void func_00928100(UnkEnm928100* self, f32 dt) {
    if (self->unk9D4 > 0.0f) {
        self->unk9D4 -= func_001EC4E0();
    }
    func_0090E200(self, dt);
    func_00417580(self);
}
