/*
 * func_0092CFF0 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x0092CFF0, 224 bytes (enemy overlay, gameplay).
 * Plays a sound/effect at the object's position: returns -1 unless the $gp global D_008713BC is set and
 * D_00872F48->unk34 is clear. Gets a 12-byte vector by value from func_001F97A0(this+0x520) (hidden return
 * pointer), maps kind 0..5 to an id through a switch (jump table @ 0x009454F0; default -1) and returns
 * func_002C5D30(id, &pos, 0, 0, 0.0f).
 * Codegen notes: `T q; q = f();` keeps the temp copy; a vector declared as `f32 v[3]` is copied with ld + lwc1,
 * while `f32 x, y, z` members are copied with three lwc1/swc1 pairs (checked).
 * Register-proven: this $a0, kind $a1 (unsigned compare sltiu), int return $v0. Float/int parameter order of
 * func_002C5D30 not recoverable; names TENTATIVE.
 */
#include "common.h"
struct UnkVec3 {
    f32 v[3];
};
struct UnkGlobal872F48 {
    u8 unk0[0x34];
    s32 unk34;
};
extern "C" s32 D_008713BC;
extern "C" UnkGlobal872F48* D_00872F48;
extern "C" UnkVec3 func_001F97A0(void* pos);
extern "C" s32 func_002C5D30(s32 id, UnkVec3* pos, s32 a, s32 b, f32 c);
struct UnkEnm92CFF0 {
    u8 unk0[0x520];
    u8 unk520[0x10];
};
extern "C" s32 func_0092CFF0(UnkEnm92CFF0* self, u32 kind) {
    s32 id;
    UnkVec3 pos;
    if (D_008713BC == 0) {
        return -1;
    }
    if (D_00872F48->unk34 != 0) {
        return -1;
    }
    pos = func_001F97A0(self->unk520);
    id = -1;
    switch (kind) {
    case 0:
        id = 0x130AE;
        break;
    case 1:
        id = 0x230AE;
        break;
    case 2:
        id = 0x330AE;
        break;
    case 3:
        id = 0x430AE;
        break;
    case 4:
        id = 0x530AE;
        break;
    case 5:
        id = 0x21BAE;
        break;
    }
    return func_002C5D30(id, &pos, 0, 0, 0.0f);
}
