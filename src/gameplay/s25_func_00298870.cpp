#include "common.h"
extern "C" void func_00298AB0(void* o, s32 a);
extern "C" void func_002994E0(void* o, s32 a);
struct S25Cn { char pad[0x1B8]; s32 lim; s32 cnt; };
extern "C" s32 func_00298870(S25Cn* o, s32 n) {
    if (n < o->lim) return -1;
    func_00298AB0(o, 0);
    func_002994E0(o, 0);
    o->lim = n;
    return ++o->cnt;
}
