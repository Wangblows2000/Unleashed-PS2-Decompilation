/*
 * func_008D1A40 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x008D1A40, 56 bytes (enemy overlay, gameplay).
 * If the float at +0xAC4 is not negative, passes it to the virtual function at vtable +0xC0 (slot 46 after
 * MW's two header words). The vptr sits at +0x1C, after 0x1C bytes of data, as MW places it.
 * A real virtual call compiles to lw/lw/jalr through $t9; an explicit function-pointer struct gives $v0
 * instead (checked), so the class is declared with 46 dummy virtuals.
 * Register-proven: this in $a0, float argument in $f12, no return value used. Names TENTATIVE.
 */
#include "common.h"
#define VPAD4(n) virtual void unk_v##n##_0(); virtual void unk_v##n##_1(); virtual void unk_v##n##_2(); virtual void unk_v##n##_3();
struct UnkEnm8D1A40 {
    u8 unk0[0x1C];
    VPAD4(0) VPAD4(1) VPAD4(2) VPAD4(3) VPAD4(4) VPAD4(5) VPAD4(6) VPAD4(7) VPAD4(8) VPAD4(9) VPAD4(10)
    virtual void unk_v44();
    virtual void unk_v45();
    virtual void unk_vC0(f32);
    u8 unk20[0xAC4 - 0x20];
    f32 unkAC4;
};
extern "C" void func_008D1A40(UnkEnm8D1A40* self) {
    if (self->unkAC4 >= 0.0f) {
        self->unk_vC0(self->unkAC4);
    }
}
