#include "common.h"
struct S { u8 p0[0x4B0]; u8 u4B0[0x20]; u8 u4D0[0x594 - 0x4D0]; s32 w594; u8 p1[0xA38 - 0x598]; u8 uA38[0xC]; u8 uA44[0x4]; u8 p2[0xEDC - 0xA48]; void* a[2][3]; };
extern "C" void func_0029BBF0(void*);
extern "C" void func_0029BC40(void*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9880(void*, s32, s32, s32, s32);
extern "C" void func_000D9BE0(void*, s32, s32, void*, s32, s32, s32);
extern "C" void func_003F96B0(void*);
extern "C" void BossDarkGaiaFirst_vfunc05_GAIA_1ST(S* s) {
    func_0029BBF0(s->uA44);
    func_000D9530(s->u4B0);
    func_000D9880(s->u4D0, s->w594, 0x80000000, 0, 1);
    func_000D9BE0(s->u4D0, s->w594, s->w594, s->uA38, 0x80000000, 0, 1);
    func_0029BC40(s->uA44);
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 3; j++) {
            if (s->a[i][j]) func_003F96B0(s->a[i][j]);
        }
    }
}
