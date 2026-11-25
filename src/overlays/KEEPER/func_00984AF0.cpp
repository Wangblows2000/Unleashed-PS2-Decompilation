#include "common.h"
struct T { u8 p0[0x520]; u8 unk520[0x1190 - 0x520]; u8 unk1190[4]; };
extern "C" void func_001F94F0(void* a, void* b);
extern "C" void func_00984AF0(T* s) {
    func_001F94F0(s->unk520, s->unk1190);
}
