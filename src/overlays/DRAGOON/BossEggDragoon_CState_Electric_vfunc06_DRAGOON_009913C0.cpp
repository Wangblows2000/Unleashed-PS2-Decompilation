#include "common.h"
struct U;
extern "C" U* func_00164070(void* s);
extern "C" void func_009860B0(U* u, s32 a);
extern "C" void func_00987610(U* u, s32 a, s32 b);
extern "C" void func_00989770(U* u, s32 a);
extern "C" void BossEggDragoon_CState_Electric_vfunc06_DRAGOON(void* s) {
    U* u = func_00164070(s);
    func_009860B0(u, 0xB8);
    func_00987610(u, 0, 0);
    func_00989770(u, 3);
}
