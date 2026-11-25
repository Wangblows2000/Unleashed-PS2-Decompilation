/*
 * func_00986F50 -- PS2ROOT/BIN/BEETLE.BIN, runtime 0x00986F50, 132 bytes (boss overlay, gameplay).
 * Updates two 3-bone sets (+0xA90, +0xB90) through func_00986FE0, then a single bone: id at +0xC90, matrix
 * written in place at +0xCA0 relative to +0x4D0 (func_0039CCB0), translation set from the node floats
 * (func_001FA0D0), and passed to func_0023B040 with the id at +0xCE4.
 * Register-proven: this $a0, call arguments. Matrix/node interpretation and names TENTATIVE.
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
extern "C" void func_001FA0D0(UnkMtx44* m, f32 x, f32 y, f32 z);
struct UnkBeetle986FE0Set {
    s32 unk0[3];
    u8 unkC[4];
    UnkMtx44 unk10[3];
    u8 unkD0[0xC];
    s32 unkDC[3];
    u8 unkE8[0x100 - 0xE8];
};
struct UnkBeetle986F50 {
    u8 unk0[0x4D0];
    UnkMtx44 unk4D0;
    u8 unk510[0x594 - 0x510];
    UnkBeetleModel* unk594;
    u8 unk598[0xA90 - 0x598];
    UnkBeetle986FE0Set unkA90;
    UnkBeetle986FE0Set unkB90;
    s32 unkC90;
    u8 unkC94[0xCA0 - 0xC94];
    UnkMtx44 unkCA0;
    u8 unkCE0[4];
    s32 unkCE4;
};
extern "C" void func_00986FE0(UnkBeetle986F50* self, UnkBeetle986FE0Set* set);
extern "C" void func_0023B040(UnkBeetle986F50* self, s32 id, UnkMtx44* m);
extern "C" void func_00986F50(UnkBeetle986F50* self) {
    UnkBeetleNode* node;
    func_00986FE0(self, &self->unkA90);
    func_00986FE0(self, &self->unkB90);
    node = func_0039CD50(self->unk594, self->unkC90);
    func_0039CCB0(self->unk594, self->unkC90, &self->unkCA0, &self->unk4D0);
    func_001FA0D0(&self->unkCA0, node->unk70, node->unk74, node->unk78);
    func_0023B040(self, self->unkCE4, &self->unkCA0);
}
