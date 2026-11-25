#include "common.h"
struct U;
extern "C" U* func_00164070(void* s);
extern "C" void func_009859A0(U* u, s32 i, s32 v);
extern "C" void func_0098ADE0(void* s) {
    U* u = func_00164070(s);
    func_009859A0(u, 4, 0x1E);
    func_009859A0(u, 5, 0x1E);
}
