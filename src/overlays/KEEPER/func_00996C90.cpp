#include "common.h"
struct T { u8 p0[0x9B0]; u32 unk9B0; u32 unk9B4; };
extern "C" void func_00996C90(T* s) {
    s->unk9B4 = s->unk9B0;
}
