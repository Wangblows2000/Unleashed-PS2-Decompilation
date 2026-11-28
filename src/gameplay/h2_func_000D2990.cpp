#include "common.h"
struct H2Vec2990 {
    f32 x;
    f32 y;
    f32 z;
};
struct H2Obj2990 {
    u8 unk0[0x1C];
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    s32 unk28;
};
extern "C" void func_000D2B00(H2Obj2990* self, void* p, void* q);
extern "C" void func_000D2990(H2Obj2990* self, s32 a1, void* a2, H2Vec2990* a3, void* t0) {
    H2Vec2990 tmp = *a3;
    self->unk28 = a1;
    self->unk1C = tmp.x;
    self->unk20 = tmp.y;
    self->unk24 = tmp.z;
    func_000D2B00(self, a2, t0);
}
