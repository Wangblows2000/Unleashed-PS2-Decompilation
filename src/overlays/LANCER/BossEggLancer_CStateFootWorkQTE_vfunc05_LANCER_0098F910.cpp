#include "common.h"
struct T { u8 p0[0x5C]; void* unk5C; };
extern "C" void* func_00164070(T* s);
extern "C" void func_00447B60(void* p);
extern "C" void BossEggLancer_CStateFootWorkQTE_vfunc05_LANCER(T* s) {
    func_00164070(s);
    func_00447B60(s->unk5C);
}
