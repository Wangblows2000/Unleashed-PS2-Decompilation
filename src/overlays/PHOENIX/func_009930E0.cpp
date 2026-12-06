#include "common.h"
struct O { u8 unk0[0x4D0]; u8 unk4D0[0xC4]; s32 unk594; u8 p[0x10D0 - 0x598]; s32 unk10D0; };
extern "C" void func_000D9530(s32);
extern "C" void func_000D99E0(void*, s32, s32, s32, s32, s32);
extern "C" void BossPhoenix_vfunc05_PHOENIX(O* s) {
    if (s->unk594) {
        func_000D9530(s->unk10D0);
        func_000D99E0(s->unk4D0, s->unk594, s->unk594, 0x205, 0, 1);
    }
}
