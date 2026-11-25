#include "common.h"
struct T { u8 p0[0x520]; u8 unk520[0xB50 - 0x520]; u8 unkB50[4]; };
extern "C" void func_001F94F0(void* a, void* b);
extern "C" void func_00987CA0(T* s) {
    func_001F94F0(s->unk520, s->unkB50);
}
