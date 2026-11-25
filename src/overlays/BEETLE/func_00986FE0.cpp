/*
 * func_00986FE0 -- PS2ROOT/BIN/BEETLE.BIN, runtime 0x00986FE0, 200 bytes (boss overlay, gameplay).
 * For each of 3 bone ids in the set: looks up the node (func_0039CD50), writes the bone's world matrix into
 * set->unk10[i] relative to the base matrix at this+0x4D0 (func_0039CCB0), copies it to a stack matrix
 * (func_001FA490), sets the copy's translation from the node's floats at +0x70..+0x78 (func_001FA0D0, $f12-$f14)
 * and hands it to func_0023B040 with the id in set->unkDC[i]. Constant trip count: loop is not rotated; the
 * test is at the bottom with bnel. Stack matrix at sp+0x70 in a 0xB0 frame.
 * Register-proven: this $a0, set $a1, call arguments. Matrix/node interpretation and names TENTATIVE.
 */
#include "common.h"
struct UnkMtx44 {
    f32 m[4][4];
};
struct UnkBeetleNode {
    u8 unk0[0x70];
    f32 unk70;
    f32 unk74;
    f32 unk78;
};
struct UnkBeetleModel;
extern "C" UnkBeetleNode* func_0039CD50(UnkBeetleModel* model, s32 id);
extern "C" void func_0039CCB0(UnkBeetleModel* model, s32 id, UnkMtx44* out, UnkMtx44* base);
extern "C" void func_001FA490(UnkMtx44* dst, UnkMtx44* src);
extern "C" void func_001FA0D0(UnkMtx44* m, f32 x, f32 y, f32 z);
struct UnkBeetle986FE0Set {
    s32 unk0[3];
    u8 unkC[4];
    UnkMtx44 unk10[3];
    u8 unkD0[0xC];
    s32 unkDC[3];
};
struct UnkBeetle986FE0 {
    u8 unk0[0x4D0];
    UnkMtx44 unk4D0;
    u8 unk510[0x594 - 0x510];
    UnkBeetleModel* unk594;
};
extern "C" void func_0023B040(UnkBeetle986FE0* self, s32 id, UnkMtx44* m);
extern "C" void func_00986FE0(UnkBeetle986FE0* self, UnkBeetle986FE0Set* set) {
    s32 i;
    for (i = 0; i < 3; i++) {
        UnkMtx44 m;
        UnkBeetleNode* node = func_0039CD50(self->unk594, set->unk0[i]);
        func_0039CCB0(self->unk594, set->unk0[i], &set->unk10[i], &self->unk4D0);
        func_001FA490(&m, &set->unk10[i]);
        func_001FA0D0(&m, node->unk70, node->unk74, node->unk78);
        func_0023B040(self, set->unkDC[i], &m);
    }
}
