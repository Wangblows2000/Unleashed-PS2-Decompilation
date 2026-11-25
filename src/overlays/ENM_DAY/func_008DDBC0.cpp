/*
 * func_008DDBC0 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x008DDBC0, 60 bytes (enemy overlay, gameplay).
 * Decreases the float at +0x204 by (float at +0x1A4) * arg; if it falls below 0 it is clamped to 0 and the byte
 * counter at +0x201 is incremented. a - b*c compiles to the EE fused adda.s/msub.s pair.
 * Signature: (this in $a0, one float in $f12) register-proven; names/types of fields TENTATIVE.
 */
#include "common.h"
struct UnkEnm8DDBC0 {
    u8 unk0[0x1A4];
    f32 unk1A4;
    u8 unk1A8[0x201 - 0x1A8];
    u8 unk201;
    u8 unk202[2];
    f32 unk204;
};
extern "C" void func_008DDBC0(UnkEnm8DDBC0* self, f32 dt) {
    self->unk204 = self->unk204 - self->unk1A4 * dt;
    if (self->unk204 < 0.0f) {
        self->unk204 = 0.0f;
        self->unk201++;
    }
}
