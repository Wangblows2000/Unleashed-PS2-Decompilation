#include "common.h"
struct M { u8 b[0x40]; };
struct P { u8 u0[0xB24]; u8 a[0x1C]; };
struct O { u8 unk0[0x4D0]; u8 unk4D0[0x10]; u8 pad[0xE74 - 0x4E0]; u8* unkE74; u8 pad2[0xE88 - 0xE78]; f32 unkE88; u8 pad3[0xE94 - 0xE8C]; s32 unkE94; };
extern "C" void func_001FA490(M*, void*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9580(M*, void*, s32, s32);
extern "C" void clsBossEggDragoonIceWall_vfunc05_DRAGOON(O* s) {
    M m;
    func_001FA490(&m, s->unk4D0);
    func_001FA090(&m, s->unkE88, s->unkE88, s->unkE88);
    func_000D9530(s->unkE74 + 0xB5C);
    func_000D9580(&m, s->unkE74 + s->unkE94 * 28 + 0xB24, 0x80000000, 0);
}
