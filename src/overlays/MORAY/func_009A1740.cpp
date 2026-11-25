/*
 * func_009A1740 -- PS2ROOT/BIN/MORAY.BIN, runtime 0x009A1740, 172 bytes (boss overlay, gameplay).
 * Evicts one of 24 object slots at +0x20: among non-null objects whose 16-bit flags at +4 have bit 0 clear,
 * picks the last one with the smallest (float)int at +0x220 (start value 3600.0, compare <=), releases it with
 * func_0099A1D0, clears the slot and decrements the count at +0x80. The int field is loaded straight into the
 * FPU (lwc1 + cvt.s.w). Constant trip count: loop not rotated; unsigned index (sltiu).
 * Register-proven: this $a0, call argument. Names/types TENTATIVE.
 */
#include "common.h"
struct UnkMoray9A1740Obj {
    u8 unk0[4];
    u16 unk4;
    u8 unk6[0x220 - 6];
    s32 unk220;
};
struct UnkMoray9A1740 {
    u8 unk0[0x20];
    UnkMoray9A1740Obj* unk20[24];
    s32 unk80;
};
extern "C" void func_0099A1D0(UnkMoray9A1740Obj* obj);
extern "C" void func_009A1740(UnkMoray9A1740* self) {
    u32 best = 0;
    f32 min = 3600.0f;
    u32 i;
    for (i = 0; i < 24; i++) {
        UnkMoray9A1740Obj* obj = self->unk20[i];
        if (obj != 0 && !(obj->unk4 & 1)) {
            f32 v = (f32)obj->unk220;
            if (v <= min) {
                min = v;
                best = i;
            }
        }
    }
    func_0099A1D0(self->unk20[best]);
    self->unk20[best] = 0;
    self->unk80--;
}
