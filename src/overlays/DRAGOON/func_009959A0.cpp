/*
 * func_009959A0 -- PS2ROOT/BIN/DRAGOON.BIN, runtime 0x009959A0, 64 bytes (boss overlay, gameplay).
 * State-handler shape: fills the record pointed to by arg1+0x10 with {2, 0, (int)float, -, byte 0} where the
 * float is read from the object at this+0xE74 (+0xBD0), and returns 1. The record pointer is reloaded for every
 * store (no alias analysis across int stores). Float to int is cvt.w.s + mfc1.
 * Register-proven: this in $a0, arg in $a1, int return in $v0. Field names/types and the bool-vs-int return
 * type are TENTATIVE.
 */
#include "common.h"
struct UnkDrg9959A0Obj {
    u8 unk0[0xBD0];
    f32 unkBD0;
};
struct UnkDrg9959A0 {
    u8 unk0[0xE74];
    UnkDrg9959A0Obj* unkE74;
};
struct UnkDrg9959A0Rec {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
};
struct UnkDrg9959A0Arg {
    u8 unk0[0x10];
    UnkDrg9959A0Rec* unk10;
};
extern "C" s32 func_009959A0(UnkDrg9959A0* self, UnkDrg9959A0Arg* arg) {
    arg->unk10->unk0 = 2;
    arg->unk10->unk4 = 0;
    arg->unk10->unk8 = (s32)self->unkE74->unkBD0;
    arg->unk10->unk10 = 0;
    return 1;
}
