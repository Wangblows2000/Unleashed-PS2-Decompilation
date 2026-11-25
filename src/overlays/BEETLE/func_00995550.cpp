/*
 * func_00995550 -- PS2ROOT/BIN/BEETLE.BIN, runtime 0x00995550, 112 bytes (boss overlay, gameplay).
 * Same pattern as func_00986F50's single-bone step, through other main-executable helpers: node lookup
 * func_000DBD30(model at +0xE8, id at +0x62C), matrix func_000DBC90 into a stack matrix (sp+0x30, frame 0x70)
 * relative to +0x4D0, translation from the node floats (func_001FA0D0), then func_0023B040 with id +0x634.
 * Register-proven: this $a0, call arguments. Interpretation and names TENTATIVE.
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
extern "C" UnkBeetleNode* func_000DBD30(UnkBeetleModel* model, s32 id);
extern "C" void func_000DBC90(UnkBeetleModel* model, s32 id, UnkMtx44* out, UnkMtx44* base);
extern "C" void func_001FA0D0(UnkMtx44* m, f32 x, f32 y, f32 z);
struct UnkBeetle995550 {
    u8 unk0[0xE8];
    UnkBeetleModel* unkE8;
    u8 unkEC[0x4D0 - 0xEC];
    UnkMtx44 unk4D0;
    u8 unk510[0x62C - 0x510];
    s32 unk62C;
    u8 unk630[4];
    s32 unk634;
};
extern "C" void func_0023B040(UnkBeetle995550* self, s32 id, UnkMtx44* m);
extern "C" void func_00995550(UnkBeetle995550* self) {
    UnkMtx44 m;
    UnkBeetleNode* node = func_000DBD30(self->unkE8, self->unk62C);
    func_000DBC90(self->unkE8, self->unk62C, &m, &self->unk4D0);
    func_001FA0D0(&m, node->unk70, node->unk74, node->unk78);
    func_0023B040(self, self->unk634, &m);
}
