/*
 * func_001D9B50 -- SLUS_218.46, 0x001D9B50, 188 bytes. Names are placeholders; original source file unknown.
 * Returns self->unkE08 minus a duration: (u32)(scale * (f32)func_001E98B0(entry)) when func_00167510 finds key
 * 0x135 in self->unk114, else the global default D_00872F3C ($gp-relative, 4 bytes).
 * Register-proven: self=$a0. Unsigned int<->float conversions are MW's inline u32 sequences.
 * TENTATIVE: names, u32 vs s32 return.
 */
#include "common.h"
struct Unk1D9B50 {
    u8 unk0[0x114];
    void* unk114;
    u8 unk118[0xE08 - 0x118];
    u32 unkE08;
};
extern "C" {
extern u32 D_00872F3C;
s32 func_00167510(void* self, void* a1, f32* out, s32 key);
u32 func_001E98B0(void* entry);
}
extern "C" u32 func_001D9B50(Unk1D9B50* self) {
    void* entry;
    f32 scale;
    u32 t;
    if (func_00167510(self->unk114, &entry, &scale, 0x135)) {
        t = (u32)(scale * (f32)func_001E98B0(entry));
    } else {
        t = D_00872F3C;
    }
    return self->unkE08 - t;
}
