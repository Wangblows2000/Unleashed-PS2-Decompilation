#include "common.h"
struct T { u8 p0[0xC0]; u8 unkC0[0x204 - 0xC0]; u8 unk204[0x21C - 0x204]; s32 unk21C; };
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9580(void* p, s32 a, u32 b, s32 c);
extern "C" void BossBarrierDevice_vfunc05_MORAY(T* s) {
    func_000D9530(s->unk204);
    func_000D9580(s->unkC0, s->unk21C, 0x80000000, 0);
}
