#include "common.h"
struct T { u8 p0[0xC0]; u8 unkC0[0x174 - 0xC0]; u8 unk174[0x190 - 0x174]; u8 unk190[0x25C - 0x190]; void* unk25C; };
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9580(void* p, void* a, u32 b, s32 c);
extern "C" void func_002F39F0(void* p);
extern "C" void BossIceBomb_vfunc05_MORAY(T* s) {
    func_000D9530(s->unk190);
    func_000D9580(s->unkC0, s->unk174, 0x101, 0);
    func_002F39F0(s->unk25C);
}
