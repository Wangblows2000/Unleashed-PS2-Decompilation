#include "common.h"
struct P { char p[0xA45]; u8 fA45; };
struct S { char p[0x50]; P* f50; };
extern "C" void* D_00872F48;
extern "C" s32 func_001ED7D0(void* p, s32 a, s32 b);
extern "C" void func_003AB390(P* p);
extern "C" void func_003AC430(P* p);
extern "C" void func_003AB900(S* s) {
    if (!func_001ED7D0(D_00872F48, 0, 0)) func_003AB390(s->f50);
    else func_003AC430(s->f50);
    s->f50->fA45 = 0;
}
