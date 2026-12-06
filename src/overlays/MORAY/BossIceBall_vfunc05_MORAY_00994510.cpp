#include "common.h"
struct T { u8 p0[0x654]; s32 unk654; u8 p1[0x668 - 0x658]; void* unk668; };
extern "C" void func_002F39F0(void* p);
extern "C" void BossIceBall_vfunc05_MORAY(T* s) {
    if (s->unk654 == 0) func_002F39F0(s->unk668);
}
