#include "common.h"
struct CVector_DRAGOON { f32 x, y, z; CVector_DRAGOON() {} virtual ~CVector_DRAGOON() {} };
struct Q { u8 b[0x40]; };
struct S {
    u8 p0[0x4B0]; u8 u4B0[0x20]; u8 u4D0[0xC4]; void* u594; u8 p1[0x9BC - 0x598]; u8 u9BC[0x14]; u8 u9D0[0x1A4];
    u8 uB74[0x2FC]; void* uE70; f32 uE74; u8 p2[8]; u8 uE80[0x40]; u8 uEC0[0x40]; CVector_DRAGOON uF00;
};
extern u8 D_0099AC50[];
extern "C" void func_000D9530(void*);
extern "C" void func_000D9BE0(void*, void*, void*, void*, s32, s32, s32);
extern "C" s32 func_0039CCA0(void*, void*);
extern "C" s32 func_0039CCB0(void*, s32, void*, s32);
extern "C" void func_001FA500(Q*, void*, void*);
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_000D9880(void*, void*, s32, s32, s32);
extern "C" CVector_DRAGOON func_001F9D00(const void*);
extern "C" CVector_DRAGOON func_00985890(const CVector_DRAGOON&, const CVector_DRAGOON&);
extern "C" void func_003F96B0(void*);
extern "C" void BossEggDragoon_vfunc05_DRAGOON(S* s) {
    if (s->u594 != 0) {
        func_000D9530(s->u4B0);
        func_000D9BE0(s->u4D0, s->u594, s->u594, s->u9BC, 0x80000000, 0, 1);
        func_000D9530(s->uB74);
        if (s->uE74 <= 0.0f) {
            func_0039CCB0(s->u594, func_0039CCA0(s->u594, D_0099AC50), s->uE80, 0);
            Q m;
            func_001FA500(&m, s->u4D0, s->uE80);
            func_001FA490(s->uE80, &m);
            func_001FA490(s->uEC0, s->uE80);
        }
        func_000D9880(s->uE80, s->u9D0, 0x80000000, 0, 1);
        func_00985890(s->uF00, func_001F9D00(s->uE80));
    }
    if (s->uE70 != 0) func_003F96B0(s->uE70);
}
