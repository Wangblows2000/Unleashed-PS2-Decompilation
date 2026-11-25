/*
 * func_0092C0E0 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x0092C0E0, 84 bytes (enemy overlay, gameplay: EggShackle).
 * Same shape as func_008EC040 with a 3-element array {0, 1, 2} (0x0093C160) and the name "EggShackle"
 * (0x009454E0). A 3-word initialiser is copied through FPU registers (lwc1/swc1), a 5-word one with a loop
 * (checked on both functions).
 * Register-proven: this $a0, arg $a1 passed through, call arguments. Names TENTATIVE.
 */
#include "common.h"
#define VPAD4(n) virtual void unk_v##n##_0(); virtual void unk_v##n##_1(); virtual void unk_v##n##_2(); virtual void unk_v##n##_3();
struct UnkEnm92C0E0 {
    u8 unk0[0x1C];
    VPAD4(0) VPAD4(1) VPAD4(2) VPAD4(3) VPAD4(4) VPAD4(5) VPAD4(6) VPAD4(7)
    virtual void unk_v32();
    virtual void unk_v33();
    virtual void unk_v34();
    virtual void unk_v94(s32 arg, s32* ids, s32 count, const char* name);
};
extern "C" void func_0092C0E0(UnkEnm92C0E0* self, s32 arg) {
    s32 ids[3] = {0, 1, 2};
    self->unk_v94(arg, ids, 3, "EggShackle");
}
