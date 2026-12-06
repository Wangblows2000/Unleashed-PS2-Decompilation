#include "common.h"
struct C4 { f32 r, g, b, a; };
struct M { u8 b[0x40]; };
struct V { f32 x, y, z; void* vt; };
extern "C" {
extern u8 D_0085A330[];
extern u8 D_0085A360[];
extern u8 D_0084A2C0[];
extern C4 D_007C2DC0;
extern V D_007C2DD0;
extern M D_007C2DE0;
void Gimmick_Construct2(void* o, void* a, void* b);
void NNMotionObject_Construct(void* p);
void NNTexList_Construct(void* p);
void func_001F9760(void* d, const void* s);
void func_001FA490(void* d, const void* s);
}
struct O {
    u8 p0[0x1C]; void* vt1C; u8 p20[0x48 - 0x20]; void* vt48; u8 p4C[0x170 - 0x4C]; s32 u170; u8 p174[0x180 - 0x174];
    u8 m180[0x2C0 - 0x180]; u8 m2C0[0x2E0 - 0x2C0]; V v2E0; C4 c2F0; V v300; M m310; C4 c350; s32 u360; f32 f364;
};
extern "C" O* CTransformGimmick_Construct(O* o, void* a, void* b) {
    Gimmick_Construct2(o, a, b);
    o->vt1C = D_0085A330;
    o->vt48 = D_0085A360;
    o->u170 = 0;
    NNMotionObject_Construct(o->m180);
    NNTexList_Construct(o->m2C0);
    o->v2E0.vt = D_0084A2C0;
    func_001F9760(&o->v2E0, &D_007C2DD0);
    o->c2F0 = D_007C2DC0;
    o->v300.vt = D_0084A2C0;
    o->v300.x = 1.0f;
    o->v300.y = 1.0f;
    o->v300.z = 1.0f;
    func_001FA490(&o->m310, &D_007C2DE0);
    o->c350 = D_007C2DC0;
    o->u360 = -1;
    o->f364 = 2.0f;
    return o;
}
/* CTransformGimmick_Construct was func_00472EF0 (address 0x00472EF0); evidence: analysis/naming/names.csv */
