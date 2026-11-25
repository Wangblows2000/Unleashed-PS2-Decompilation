/*
 * func_009968C0 -- PS2ROOT/BIN/DRAGOON.BIN, runtime 0x009968C0, 184 bytes (boss overlay, gameplay).
 * Returns 0 if bit 0 of the 16-bit flags at +4 is set. Otherwise, if the float at +0x524 is at most
 * 1.0 + the float at (+0xEB4)->+0xBA4, triggers effect 0xC3 (func_00985D30) and 0x424AE (func_00989590) on the
 * object at +0xEB4, calls virtual slot 38 (vtable +0xA0, vptr at +0x1C), calls func_00996980(this) and
 * returns 1; else returns 0.
 * Register-proven: this $a0, int return $v0, call arguments. Float/int parameter order of the callees,
 * names and types TENTATIVE.
 */
#include "common.h"
#define VPAD4(n) virtual void unk_v##n##_0(); virtual void unk_v##n##_1(); virtual void unk_v##n##_2(); virtual void unk_v##n##_3();
struct UnkDrg9968C0Obj {
    u8 unk0[0xBA4];
    f32 unkBA4;
};
extern "C" void func_00985D30(UnkDrg9968C0Obj* a, s32 id, void* pos, s32 flag, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);
extern "C" void func_00989590(UnkDrg9968C0Obj* a, s32 id, s32 b, s32 c, void* d);
struct UnkDrg9968C0 {
    u8 unk0[4];
    u16 unk4;
    u8 unk6[0x1C - 6];
    VPAD4(0) VPAD4(1) VPAD4(2) VPAD4(3) VPAD4(4) VPAD4(5) VPAD4(6) VPAD4(7) VPAD4(8)
    virtual void unk_v36();
    virtual void unk_v37();
    virtual void unk_vA0();
    u8 unk20[0x4D0 - 0x20];
    u8 unk4D0[0x520 - 0x4D0];
    u8 unk520[4];
    f32 unk524;
    u8 unk528[0xEB4 - 0x528];
    UnkDrg9968C0Obj* unkEB4;
};
extern "C" void func_00996980(UnkDrg9968C0* self);
extern "C" s32 func_009968C0(UnkDrg9968C0* self) {
    if (self->unk4 & 1) {
        return 0;
    }
    if (self->unk524 <= 1.0f + self->unkEB4->unkBA4) {
        func_00985D30(self->unkEB4, 0xC3, self->unk4D0, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        func_00989590(self->unkEB4, 0x424AE, 3, -1, self->unk520);
        self->unk_vA0();
        func_00996980(self);
        return 1;
    }
    return 0;
}
